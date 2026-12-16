// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors
//
// The log's writer (log.h): the level, the session's file and its rotation, the recent lines, the
// header and the home folder that tidy() hides. One lock guards the file and what is kept.

#include "log.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <format>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>

#include "common/crash.h"
#include "common/env.h"
#include "common/line_ring.h"

#if defined(__ANDROID__)
#include <android/log.h>
#endif

namespace openrac::log {
namespace {

namespace fs = std::filesystem;

// Returns the level OPENRAC_LOG names: debug or verbose, and Info for any other value or none.
Level initial_level() {
    const std::optional<std::string_view> named = env::value(env::Var::Log);

    // Each of the two levels below Info is named by its whole word, nothing else.
    if (named == "debug") {
        return Level::Debug;
    }

    // Verbose, the level between Debug and Info.
    if (named == "verbose") {
        return Level::Verbose;
    }

    return Level::Info;
}

// Returns the level the log keeps, read from OPENRAC_LOG at the first call. Read there rather than
// at static initialisation, so that env's one reading of the environment is not taken before main.
Level& current_level() {
    static Level level = initial_level();

    return level;
}

// Returns the player's home folder from the environment without its trailing slashes; empty when
// it is unset or is the root.
std::string find_home() {
#if defined(_WIN32)
    std::string h = env::system_variable("USERPROFILE").value_or("");
#else
    std::string h = env::system_variable("HOME").value_or("");
#endif
    // The folder has to end where its name does, for tidy() to check the character after it.
    while (h.size() > 1 && (h.back() == '/' || h.back() == '\\')) {
        h.pop_back();
    }

    // A home of "/" (a service account) would turn every path into ~: none then.
    return h.size() > 1 ? h : std::string();
}

// How many different texts the repeat check follows at once (OPENRAC_LOG_REPEAT), how long one
// text's window is, and how much of a held-back text its summary line repeats.
constexpr std::size_t kRepeatSlots = 32;
constexpr std::int64_t kRepeatWindowMs = 1000;
constexpr std::size_t kRepeatTextBytes = 120;

// One text the repeat check follows: its lines in the window now, and how many of them were held
// back. A slot with no key is free.
struct RepeatSlot {
    std::uint64_t key = 0;       // the hash of its level and text (repeat_key); 0: the slot is free
    std::int64_t window_ms = 0;  // when its window began, on elapsed_ms()'s clock
    long seen = 0;               // the lines of the window, written or held back
    long held = 0;               // of them, the lines not written
    Level level = Level::Info;   // the level its lines have
    std::size_t length = 0;      // the bytes of `text` in use
    bool cut = false;            // the text was longer than kRepeatTextBytes
    char text[kRepeatTextBytes + 1] = {};  // the start of the text, for the summary line
};

// The log's state. `lock` guards every part, and every writer takes it. The crash handler reads
// `fd`, `recent`, `header_copy` and `header_length` without it (log.h), so those are fixed-size
// storage that needs no allocation. Nothing here has a destructor that closes the file: the log
// keeps working while other statics are destroyed at exit.
struct LogState {
    std::mutex lock;            // Guards every member below.
    std::FILE* file = nullptr;  // The session's file or set_file's; null when none is open.
    int fd = -1;                // file's descriptor, for the crash report; -1 when none is open.
    std::size_t written = 0;    // Bytes written to file since it was opened.
    bool limit_told = false;    // True once file has said it reached kSessionFileLimit.

    // OPENRAC_LOG_TIME and OPENRAC_LOG_REPEAT, read at the first line unless set_timestamps and
    // set_repeat_limit set them before: -1 not read yet.
    int timestamps = -1;    // 1: each line starts with its time, 0: not
    int repeat_limit = -1;  // the lines of one text written a second; 0: every line
    std::array<RepeatSlot, kRepeatSlots> repeats{};  // the texts followed; used with a limit only

    // The last lines for a crash report: 200 of up to 300 bytes (60 KB), kept from the start.
    LineRing<200, 300> recent;

    // The header, kept in a buffer of its own so the crash handler reads it without allocating.
    std::string header;             // Every header line so far.
    char header_copy[8192]{};       // The start of header, 8 KB; a longer header is cut here.
    std::size_t header_length = 0;  // The bytes of header_copy in use.
};

// The log's one state, behind the free functions of log.h; the crash handler reads part of it.
// NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables): log.h API; crash handler
constinit LogState g_log;

// Returns the word in brackets that starts a line of `level`.
const char* prefix(Level level) {
    // Each level has its own word.
    switch (level) {
        case Level::Debug:  // OPENRAC_LOG=debug
            return "debug";
        case Level::Verbose:  // OPENRAC_LOG=verbose
            return "verbose";
        case Level::Info:  // the default level
            return "info";
        case Level::Warn:  // written out in full
            return "warning";
        case Level::Error:  // never dropped
            return "error";
    }

    // Only a value outside the enum, made by a cast, gets here.
    return "?";
}

// Closes the open file, if any. The caller holds g_log.lock.
void close_file() {
    // Before a session starts, or after set_file stops one, no file is open.
    if (g_log.file != nullptr) {
        // NOLINTNEXTLINE(cppcoreguidelines-owning-memory): raw FILE*, never closed at exit
        std::fclose(g_log.file);
        g_log.file = nullptr;
        g_log.fd = -1;
    }
}

// Closes the open file and opens `path` with std::fopen's `mode`, its size counted from 0. A null
// or empty `path`, or a failed open, leaves no file open. The caller holds g_log.lock.
void open_file(const char* path, const char* mode) {
    close_file();
    g_log.written = 0;
    g_log.limit_told = false;

    // An empty path is how set_file is told to stop writing to a file.
    if (path != nullptr && path[0] != '\0') {
        // NOLINTNEXTLINE(cppcoreguidelines-owning-memory): raw FILE*, never closed at exit
        g_log.file = std::fopen(path, mode);
        // A failed open leaves no descriptor for the crash report.
        g_log.fd = g_log.file != nullptr ? fileno(g_log.file) : -1;
    }
}

// Writes `line` and a newline to the open file and flushes it at once, counting the bytes; does
// nothing when no file is open. The caller holds g_log.lock. It does not check the size limit.
void to_file(std::string_view line) {
    // Before a session starts, or after set_file stops one, no file is open.
    if (g_log.file == nullptr) {
        return;
    }

    std::fwrite(line.data(), 1, line.size(), g_log.file);
    std::fputc('\n', g_log.file);
    std::fflush(g_log.file);
    g_log.written += line.size() + 1;
}

// Returns the milliseconds since the first line that asked for the time: the log's first line, when
// the time or the repeat check is on from the start.
std::int64_t elapsed_ms() {
    static const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now() - start
    )
        .count();
}

// Returns whether each line starts with its time, reading OPENRAC_LOG_TIME at the first call. The
// caller holds g_log.lock.
bool stamping() {
    // Read once; set_timestamps may have set it before.
    if (g_log.timestamps < 0) {
        g_log.timestamps = env::flag(env::Var::LogTime) ? 1 : 0;
    }

    return g_log.timestamps != 0;
}

// Returns the lines of one text written a second (0: all of them), reading OPENRAC_LOG_REPEAT at
// the first call. The caller holds g_log.lock.
int repeat_limit() {
    // Read once; set_repeat_limit may have set it before.
    if (g_log.repeat_limit < 0) {
        g_log.repeat_limit = static_cast<int>(
            std::clamp<std::int64_t>(env::integer(env::Var::LogRepeat, 0), 0, 1'000'000'000)
        );
    }

    return g_log.repeat_limit;
}

// Writes one line to stderr (and Android's log), to the recent lines and to the open file, with its
// time when that is asked for. The caller holds g_log.lock.
void emit(Level level, std::string_view message) {
    // The seconds since the first line, "+12.345s ", or nothing.
    char stamp[40] = "";

    if (stamping()) {
        const long long ms = elapsed_ms();

        std::snprintf(stamp, sizeof(stamp), "+%lld.%03llds ", ms / 1000, ms % 1000);
    }

    // stderr gets the message as it came; %.*s takes its length as an int.
    std::fprintf(
        stderr,
        "%s[%s] %.*s\n",
        stamp,
        prefix(level),
        static_cast<int>(message.size()),
        message.data()
    );
#if defined(__ANDROID__)
    // The game's activity has a stderr that goes nowhere (a windowless program's is read by the
    // launcher): Android's log (logcat) has it too. Verbose and Debug both go as its debug level.
    const int priority = level == Level::Error  ? ANDROID_LOG_ERROR
                         : level == Level::Warn ? ANDROID_LOG_WARN
                         : level == Level::Info ? ANDROID_LOG_INFO
                                                : ANDROID_LOG_DEBUG;
    __android_log_print(
        priority, "OpenRAC", "%.*s", static_cast<int>(message.size()), message.data()
    );
#endif
    // The line kept in memory and written to the file has the home folder as ~.
    std::string line = stamp;

    line += "[";
    line += prefix(level);
    line += "] ";
    line += message;
    line = tidy(line);
    g_log.recent.push(line);

    // Past the file's size limit only warnings and errors go in; the rest stays on stderr.
    if (g_log.written >= kSessionFileLimit && level < Level::Warn) {
        // The file says once why its lines stop.
        if (!g_log.limit_told) {
            g_log.limit_told = true;
            to_file(
                "[warning] this session's log reached its limit: from here only warnings and "
                "errors are written "
                "to it (OPENRAC_LOG or a probe left on?)"
            );
        }

        return;
    }

    to_file(line);
}

// Returns a hash of a line's level and text. From a warning up, a run of digits counts as one
// character, so an error that differs from the last only by a number (a frame, a sector) is the
// same text: those are the lines that repeat by the million.
std::uint64_t repeat_key(Level level, std::string_view text) {
    constexpr std::uint64_t kBasis = 0xcbf29ce484222325ull;
    constexpr std::uint64_t kPrime = 0x100000001b3ull;
    std::uint64_t hash = (kBasis ^ static_cast<unsigned char>(level)) * kPrime;
    const bool ignore_numbers = level >= Level::Warn;
    bool in_digits = false;

    // Each character of the text; a run of digits is one '#' where numbers are ignored.
    for (const char c : text) {
        const bool digit = c >= '0' && c <= '9';

        if (ignore_numbers && digit) {
            // Only the run's first digit counts.
            if (!in_digits) {
                hash = (hash ^ static_cast<unsigned char>('#')) * kPrime;
            }

            in_digits = true;
            continue;
        }

        in_digits = false;
        hash = (hash ^ static_cast<unsigned char>(c)) * kPrime;
    }

    // 0 marks a free slot.
    return hash != 0 ? hash : 1;
}

// Writes the "(repeated ...)" line for the lines a slot held back, and starts its window afresh.
// The caller holds g_log.lock.
void summarise(RepeatSlot& slot, std::int64_t now) {
    // A window with nothing held back says nothing.
    if (slot.held > 0) {
        emit(
            slot.level,
            std::format(
                "(repeated {} more times: {}{})",
                slot.held,
                std::string_view(slot.text, slot.length),
                slot.cut ? " ..." : ""
            )
        );
    }

    slot.window_ms = now;
    slot.seen = 0;
    slot.held = 0;
}

// Writes the summary of every text that has lines held back. The caller holds g_log.lock.
void summarise_all() {
    const std::int64_t now = elapsed_ms();

    // Each text followed.
    for (RepeatSlot& slot : g_log.repeats) {
        // A free slot holds nothing back.
        if (slot.key != 0) {
            summarise(slot, now);
        }
    }
}

// Returns whether this line is a repeat that is not written (OPENRAC_LOG_REPEAT is on): more of one
// text than the limit allows in the second since its window began. The first lines of a text are
// never held back. The lines held back by the texts whose second has ended are told here, before
// this line. The caller holds g_log.lock.
bool hold_back(Level level, std::string_view message) {
    const std::int64_t now = elapsed_ms();
    const long allowed = repeat_limit();

    // A text whose second ended tells what it held back, whether or not it comes again.
    for (RepeatSlot& slot : g_log.repeats) {
        if (slot.key != 0 && slot.held > 0 && now - slot.window_ms >= kRepeatWindowMs) {
            summarise(slot, now);
        }
    }

    const std::uint64_t key = repeat_key(level, message);
    RepeatSlot* found = nullptr;
    // The slot this text takes when it is new: a free one, or the oldest.
    RepeatSlot* victim = nullptr;

    // The text's own slot, if it has one.
    for (RepeatSlot& slot : g_log.repeats) {
        if (slot.key == key) {
            found = &slot;
            break;
        }

        // A free slot first, then the one whose window began longest ago.
        if (victim == nullptr
            || (victim->key != 0 && (slot.key == 0 || slot.window_ms < victim->window_ms))) {
            victim = &slot;
        }
    }

    // A new text takes the victim's slot, whose held-back lines are told first.
    if (found == nullptr) {
        found = victim;

        if (found->key != 0) {
            summarise(*found, now);
        }

        const std::size_t n = std::min(message.size(), kRepeatTextBytes);

        *found = RepeatSlot{};
        found->key = key;
        found->window_ms = now;
        found->level = level;
        std::memcpy(found->text, message.data(), n);
        found->length = n;
        found->cut = message.size() > n;
    }

    // The last window ended with nothing held back: the next one begins with this line.
    if (now - found->window_ms >= kRepeatWindowMs) {
        found->window_ms = now;
        found->seen = 0;
        found->held = 0;
    }

    ++found->seen;

    // The first lines of a window are written as they come.
    if (found->seen <= allowed) {
        return false;
    }

    ++found->held;

    return true;
}

}  // namespace

void set_level(Level level) {
    current_level() = level;
}

Level level() {
    return current_level();
}

const std::string& home() {
    static const std::string h = find_home();

    return h;
}

std::string tidy(std::string_view text) {
    const std::string& h = home();
    std::string out(text);

    // With no home folder known there is nothing to replace.
    if (h.empty()) {
        return out;
    }

    // Every place the folder's text appears is looked at, each search starting one past the last.
    for (std::size_t at = out.find(h); at != std::string::npos; at = out.find(h, at + 1)) {
        // Only the folder itself or a path in it ("/Users/ann" in "/Users/anna" is someone else).
        const std::size_t end = at + h.size();

        // These are the characters that can follow the folder in a path or a message.
        if (end == out.size() || out[end] == '/' || out[end] == '\\' || out[end] == ' '
            || out[end] == '"' || out[end] == '\'' || out[end] == ':' || out[end] == ','
            || out[end] == ')') {
            out.replace(at, h.size(), "~");
        }
    }

    return out;
}

void set_file(const char* path) {
    const std::scoped_lock hold(g_log.lock);

    open_file(path, "a");
}

fs::path session_file(const fs::path& dir, const std::string& name, int n) {
    // This session's file, number 0, has no number in its name.
    return n == 0 ? dir / (name + ".log") : dir / (name + "." + std::to_string(n) + ".log");
}

void rotate(const fs::path& dir, const std::string& name, int keep) {
    std::error_code ec;

    // With no earlier logs kept, the last one is removed rather than moved along.
    if (keep <= 0) {
        fs::remove(session_file(dir, name, 0), ec);
        return;
    }

    // The oldest kept log goes, to make room for the one behind it.
    fs::remove(session_file(dir, name, keep), ec);

    // Each log moves one number up, the oldest first, so none is written over.
    for (int n = keep - 1; n >= 0; --n) {
        const fs::path from = session_file(dir, name, n);

        // Fewer earlier runs than `keep` leave some numbers with no log.
        if (fs::exists(from, ec)) {
            fs::rename(from, session_file(dir, name, n + 1), ec);
        }
    }
}

bool open_session(const fs::path& dir, const std::string& name, int keep) {
    const std::scoped_lock hold(g_log.lock);

    // The old file is closed before the renames move it along.
    close_file();
    std::error_code ec;

    fs::create_directories(dir, ec);
    rotate(dir, name, keep);
    open_file(session_file(dir, name, 0).string().c_str(), "w");

    return g_log.file != nullptr;
}

bool open_session_file(const fs::path& file) {
    const std::scoped_lock hold(g_log.lock);

    close_file();
    std::error_code ec;

    // A bare file name has no folder to make.
    if (file.has_parent_path()) {
        fs::create_directories(file.parent_path(), ec);
    }

    open_file(file.string().c_str(), "w");

    return g_log.file != nullptr;
}

void set_timestamps(bool on) {
    const std::scoped_lock hold(g_log.lock);

    g_log.timestamps = on ? 1 : 0;
}

void set_repeat_limit(int times) {
    const std::scoped_lock hold(g_log.lock);

    // What the old limit held back is told, and the texts followed are forgotten.
    summarise_all();
    g_log.repeats.fill(RepeatSlot{});
    g_log.repeat_limit = std::max(times, 0);
}

void flush_repeats() {
    const std::scoped_lock hold(g_log.lock);

    summarise_all();
}

void header(std::string_view line, bool write_it) {
    const std::string text = tidy(line);
    const std::scoped_lock hold(g_log.lock);

    g_log.header += text;
    g_log.header += '\n';
    // The crash handler's copy keeps what fits in its buffer.
    const std::size_t n = std::min(g_log.header.size(), sizeof(g_log.header_copy));

    std::copy_n(g_log.header.data(), n, g_log.header_copy);
    g_log.header_length = n;

    // A fact the log already gave in its own words is kept for crash reports only.
    if (write_it) {
        to_file(text);
    }
}

std::string header_text() {
    const std::scoped_lock hold(g_log.lock);

    return g_log.header;
}

void write(Level level, std::string_view message) {
    const std::scoped_lock hold(g_log.lock);

    // With OPENRAC_LOG_REPEAT, the repeats of a text past the limit are told in one line, later.
    if (repeat_limit() > 0 && hold_back(level, message)) {
        return;
    }

    emit(level, message);
}

void fatal(std::string_view message) {
    // The message is logged first, so the report's recent lines end with it.
    write(Level::Error, message);
    const std::string reason(message);

    crash::report(reason.c_str(), crash::Kind::Fatal);
    std::exit(1);
}

int file_descriptor() {
    return g_log.fd;
}

std::string_view header_for_crash() {
    return std::string_view(g_log.header_copy, g_log.header_length);
}

void recent_lines(void (*emit)(const char*, std::size_t, void*), void* context) {
    // Called once for each kept line, oldest first, on the caller's thread.
    g_log.recent.each([&](const char* text, std::size_t length) { emit(text, length, context); });
}

}  // namespace openrac::log
