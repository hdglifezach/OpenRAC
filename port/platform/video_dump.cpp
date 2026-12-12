// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors
//
// The video video_dump.h declares. On the drawing thread each frame is blitted, scaled to the
// first frame's size and turned upright, into a framebuffer of the video's own, and read from there
// into one of three pixel-pack buffers behind a fence: the frame read two frames ago is mapped then,
// so the card never waits for the read. A writer thread hands the pictures to ffmpeg's stdin as raw
// BGRA. Each picture goes to the slot of the timeline it was drawn in (the audio dump's samples,
// the game's tick, or the wall clock); a slot no frame was drawn in repeats the picture before it,
// so the video keeps 60 pictures a second in step with the sound. A full queue waits, it never drops.
//
// Sources for the (documented) facts: Khronos' OpenGL headers (the GL enums), ffmpeg's rawvideo
// demuxer and h264_nvenc options.

#include "platform/video_dump.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <format>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <type_traits>
#include <vector>

#include <SDL3/SDL.h>

#include "common/crash.h"
#include "common/env.h"
#include "common/log.h"

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace openrac::platform::video_dump {
namespace {

// ---- OpenGL, through the context's loader (the enums from Khronos' headers) ----

using GLenum = unsigned int;
using GLuint = unsigned int;
using GLint = int;
using GLsizei = int;
using GLbitfield = unsigned int;
using GLboolean = unsigned char;
using GLsizeiptr = std::ptrdiff_t;
using GLintptr = std::ptrdiff_t;
using GLsync = struct __GLsync*;
using GLuint64 = std::uint64_t;

constexpr GLenum kReadFramebuffer = 0x8CA8;
constexpr GLenum kDrawFramebuffer = 0x8CA9;
constexpr GLenum kReadFramebufferBinding = 0x8CAA;
constexpr GLenum kDrawFramebufferBinding = 0x8CA6;
constexpr GLenum kRenderbuffer = 0x8D41;
constexpr GLenum kColorAttachment0 = 0x8CE0;
constexpr GLenum kRgba8 = 0x8058;
constexpr GLenum kPixelPackBuffer = 0x88EB;
constexpr GLenum kPixelPackBufferBinding = 0x88ED;
constexpr GLenum kStreamRead = 0x88E1;
constexpr GLenum kBgra = 0x80E1;
constexpr GLenum kUnsignedByte = 0x1401;
constexpr GLbitfield kColorBufferBit = 0x4000;
constexpr GLenum kLinear = 0x2601;
constexpr GLenum kNearest = 0x2600;
constexpr GLbitfield kMapReadBit = 0x0001;
constexpr GLenum kSyncGpuCommandsComplete = 0x9117;
constexpr GLbitfield kSyncFlushCommandsBit = 0x0001;
constexpr GLenum kWaitFailed = 0x911D;
constexpr GLenum kPackAlignment = 0x0D05;
constexpr GLenum kScissorTest = 0x0C11;
constexpr GLenum kFramebufferSrgb = 0x8DB9;
constexpr GLenum kBack = 0x0405;
constexpr GLenum kReadBuffer = 0x0C02;

struct Gl {
    void (*GetIntegerv)(GLenum, GLint*) = nullptr;
    GLboolean (*IsEnabled)(GLenum) = nullptr;
    void (*Enable)(GLenum) = nullptr;
    void (*Disable)(GLenum) = nullptr;
    void (*ReadBuffer)(GLenum) = nullptr;
    void (*PixelStorei)(GLenum, GLint) = nullptr;
    void (*GenFramebuffers)(GLsizei, GLuint*) = nullptr;
    void (*BindFramebuffer)(GLenum, GLuint) = nullptr;
    void (*GenRenderbuffers)(GLsizei, GLuint*) = nullptr;
    void (*BindRenderbuffer)(GLenum, GLuint) = nullptr;
    void (*RenderbufferStorage)(GLenum, GLenum, GLsizei, GLsizei) = nullptr;
    void (*FramebufferRenderbuffer)(GLenum, GLenum, GLenum, GLuint) = nullptr;
    void (*BlitFramebuffer)(
        GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum
    ) = nullptr;
    void (*GenBuffers)(GLsizei, GLuint*) = nullptr;
    void (*BindBuffer)(GLenum, GLuint) = nullptr;
    void (*BufferData)(GLenum, GLsizeiptr, const void*, GLenum) = nullptr;
    void (*ReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*) = nullptr;
    void* (*MapBufferRange)(GLenum, GLintptr, GLsizeiptr, GLbitfield) = nullptr;
    GLboolean (*UnmapBuffer)(GLenum) = nullptr;
    GLsync (*FenceSync)(GLenum, GLbitfield) = nullptr;
    GLenum (*ClientWaitSync)(GLsync, GLbitfield, GLuint64) = nullptr;
    void (*DeleteSync)(GLsync) = nullptr;

    // Every function found: false when the context lacks one (no video then).
    bool load() {
        bool all = true;

        const auto get = [&all](auto& fn, const char* name) {
            fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(
                SDL_GL_GetProcAddress(name)
            );
            all = all && fn != nullptr;
        };
        get(GetIntegerv, "glGetIntegerv");
        get(IsEnabled, "glIsEnabled");
        get(Enable, "glEnable");
        get(Disable, "glDisable");
        get(ReadBuffer, "glReadBuffer");
        get(PixelStorei, "glPixelStorei");
        get(GenFramebuffers, "glGenFramebuffers");
        get(BindFramebuffer, "glBindFramebuffer");
        get(GenRenderbuffers, "glGenRenderbuffers");
        get(BindRenderbuffer, "glBindRenderbuffer");
        get(RenderbufferStorage, "glRenderbufferStorage");
        get(FramebufferRenderbuffer, "glFramebufferRenderbuffer");
        get(BlitFramebuffer, "glBlitFramebuffer");
        get(GenBuffers, "glGenBuffers");
        get(BindBuffer, "glBindBuffer");
        get(BufferData, "glBufferData");
        get(ReadPixels, "glReadPixels");
        get(MapBufferRange, "glMapBufferRange");
        get(UnmapBuffer, "glUnmapBuffer");
        get(FenceSync, "glFenceSync");
        get(ClientWaitSync, "glClientWaitSync");
        get(DeleteSync, "glDeleteSync");

        return all;
    }
};

// ---- The encoder: ffmpeg reading raw BGRA on its stdin ----

using Picture = std::shared_ptr<const std::vector<std::uint8_t>>;

#if !defined(_WIN32)
// popen uses a shell. Keep the output and log names each in a single literal argument.
std::string shell_argument(std::string_view value) {
    std::string quoted = "'";

    for (const char ch : value) {
        if (ch == '\'') {
            quoted += "'\\''";
        } else {
            quoted += ch;
        }
    }

    return quoted + "'";
}
#endif

class Encoder {
public:
    // Starts ffmpeg for `width` x `height` pictures at 60 a second into `path`; false when it could
    // not be started.
    bool start(const std::string& path, int width, int height) {
#if defined(_WIN32)
        const std::string output_arg = '"' + path + '"';
#else
        const std::string output_arg = shell_argument(path);
#endif
        const std::string args = std::format(
            "ffmpeg -hide_banner -loglevel error -y -f rawvideo -pix_fmt bgra -s {}x{} -framerate "
            "60 -i - "
            "-c:v h264_nvenc -preset p5 -tune hq -rc vbr -cq 19 -b:v 0 -g 120 -pix_fmt yuv420p {}",
            width,
            height,
            output_arg
        );
#if defined(_WIN32)
        // The pipe's read end goes to the child; no console window opens for it.
        SECURITY_ATTRIBUTES inherit{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
        HANDLE read_end = nullptr;
        HANDLE write_end = nullptr;

        if (!CreatePipe(&read_end, &write_end, &inherit, 8u << 20)) {
            return false;
        }

        SetHandleInformation(write_end, HANDLE_FLAG_INHERIT, 0);
        const std::string log_path = path + ".ffmpeg.log";

        HANDLE log = CreateFileA(
            log_path.c_str(),
            GENERIC_WRITE,
            FILE_SHARE_READ,
            &inherit,
            CREATE_ALWAYS,
            FILE_ATTRIBUTE_NORMAL,
            nullptr
        );
        STARTUPINFOA si{};

        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdInput = read_end;
        si.hStdOutput = log != INVALID_HANDLE_VALUE ? log : nullptr;
        si.hStdError = si.hStdOutput;
        PROCESS_INFORMATION pi{};
        std::string line = args;

        const BOOL ok = CreateProcessA(
            nullptr,
            line.data(),
            nullptr,
            nullptr,
            TRUE,
            CREATE_NO_WINDOW,
            nullptr,
            nullptr,
            &si,
            &pi
        );
        CloseHandle(read_end);

        if (log != INVALID_HANDLE_VALUE) {
            CloseHandle(log);
        }

        if (!ok) {
            CloseHandle(write_end);
            return false;
        }

        CloseHandle(pi.hThread);
        m_process = pi.hProcess;
        m_pipe.store(write_end);
        return true;
#else
        m_pipe_file = popen((args + " 2>" + shell_argument(path + ".ffmpeg.log")).c_str(), "w");
        return m_pipe_file != nullptr;
#endif
    }

    // Writes one picture; false once the pipe is gone (ffmpeg ended, or the crash hook closed it).
    bool write(const std::vector<std::uint8_t>& picture) {
#if defined(_WIN32)
        const HANDLE pipe = m_pipe.load();
        std::size_t done = 0;

        while (pipe != nullptr && done < picture.size()) {
            DWORD wrote = 0;

            const DWORD want =
                static_cast<DWORD>(std::min<std::size_t>(picture.size() - done, 1u << 24));

            if (!WriteFile(pipe, picture.data() + done, want, &wrote, nullptr) || wrote == 0) {
                return false;
            }

            done += wrote;
        }

        return pipe != nullptr;
#else
        return m_pipe_file != nullptr
               && std::fwrite(picture.data(), 1, picture.size(), m_pipe_file) == picture.size();
#endif
    }

    // Ends the input and waits (up to 60 s) for ffmpeg to finish the file.
    void finish() {
#if defined(_WIN32)
        if (const HANDLE pipe = m_pipe.exchange(nullptr)) {
            CloseHandle(pipe);
        }

        if (m_process != nullptr) {
            WaitForSingleObject(m_process, 60000);
            CloseHandle(m_process);
            m_process = nullptr;
        }
#else
        if (m_pipe_file != nullptr) {
            pclose(m_pipe_file);
            m_pipe_file = nullptr;
        }
#endif
    }

    // From the crash handler: only lets go of the pipe, so ffmpeg sees the input end and closes
    // the file by itself.
    void abandon() {
#if defined(_WIN32)
        if (const HANDLE pipe = m_pipe.exchange(nullptr)) {
            CloseHandle(pipe);
        }
#else
        if (m_pipe_file != nullptr) {
            ::close(fileno(m_pipe_file));
        }
#endif
    }

private:
#if defined(_WIN32)
    std::atomic<HANDLE> m_pipe{nullptr};
    HANDLE m_process = nullptr;
#else
    std::FILE* m_pipe_file = nullptr;
#endif
};

// ---- The state ----

constexpr int kRing = 3;  // pixel-pack buffers: a frame is mapped two frames after its read
constexpr std::size_t kQueued = 8;  // pictures waiting for the encoder before capture waits
constexpr std::uint64_t kSamplesPerSlot = 48000 / 60;

struct Pending {
    GLuint buffer = 0;
    GLsync fence = nullptr;
    std::int64_t slot = 0;
};

struct State {
    std::mutex lock;
    std::condition_variable changed;
    std::deque<Picture> queue;  // pictures for the writer, in order
    bool ending = false;        // close(): the writer writes what is queued and stops
    std::thread writer;
    Encoder encoder;

    // The drawing thread's own.
    bool started = false;
    bool failed = false;
    Gl gl;
    int width = 0;
    int height = 0;
    GLuint framebuffer = 0;
    GLuint colour = 0;
    GLuint buffers[kRing] = {};
    int next = 0;                 // the ring's next buffer
    std::deque<Pending> pending;  // reads not yet mapped, oldest first
    std::int64_t last_slot = -1;  // the last slot handed on
    Picture last;                 // its picture
    std::int64_t first_tick = -1;
    std::uint64_t pictures = 0;  // pictures handed on, repeats included
    std::uint64_t repeats = 0;
    std::uint64_t waits = 0;  // pictures that waited for the encoder
};

State& state() {
    static State s;

    return s;
}

std::atomic<AudioClock> g_audio_clock{nullptr};
std::atomic<bool> g_closed{false};

std::chrono::steady_clock::time_point epoch() {
    static const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

    return start;
}

const std::optional<std::string>& path() {
    static const std::optional<std::string> value = [] {
        const std::optional<std::string_view> v = env::value(env::Var::VideoDump);
        return v && !v->empty() ? std::optional<std::string>(std::string(*v)) : std::nullopt;
    }();

    return value;
}

// The slot of the timeline now: the audio dump's samples, else the game's tick when sound goes by
// ticks, else the wall clock.
std::int64_t slot_now(State& s) {
    if (const AudioClock clock = g_audio_clock.load()) {
        return static_cast<std::int64_t>(clock() / kSamplesPerSlot);
    }

    if (env::flag(env::Var::AudioTicked)) {
        const long tick = crash::state().frame;

        if (s.first_tick < 0) {
            s.first_tick = tick;
        }

        return tick - s.first_tick;
    }

    const auto since = std::chrono::steady_clock::now() - epoch();

    return std::chrono::duration_cast<std::chrono::microseconds>(since).count() * 60 / 1000000;
}

void write_loop() {
    State& s = state();

    for (;;) {
        Picture picture;

        {
            std::unique_lock guard(s.lock);
            s.changed.wait(guard, [&s] { return !s.queue.empty() || s.ending; });

            if (s.queue.empty()) {
                return;
            }

            picture = std::move(s.queue.front());
            s.queue.pop_front();
        }
        s.changed.notify_all();

        if (!s.encoder.write(*picture)) {
            log::warn(
                "OPENRAC_VIDEO_DUMP: the encoder stopped taking pictures (see {}.ffmpeg.log)",
                *path()
            );
            std::lock_guard guard(s.lock);

            s.queue.clear();
            s.ending = true;
            return;
        }
    }
}

// Hands a picture to the writer, waiting while the queue is full.
void hand_on(State& s, const Picture& picture) {
    std::unique_lock guard(s.lock);

    if (s.ending) {
        return;
    }

    if (s.queue.size() >= kQueued) {
        ++s.waits;
        s.changed.wait(guard, [&s] { return s.queue.size() < kQueued || s.ending; });
    }

    s.queue.push_back(picture);
    s.changed.notify_all();
}

// The picture for `slot`: the slots before it with no frame repeat the last picture (black before
// the first), and a second frame in a slot already handed on is left out.
void place(State& s, std::int64_t slot, const Picture& picture) {
    if (slot <= s.last_slot) {
        return;
    }

    if (!s.last) {
        auto black = std::make_shared<std::vector<std::uint8_t>>(picture->size(), std::uint8_t{0});

        for (std::size_t i = 3; i < black->size(); i += 4) {
            (*black)[i] = 0xFF;  // opaque
        }

        s.last = std::move(black);
    }

    for (std::int64_t k = s.last_slot + 1; k < slot; ++k) {
        hand_on(s, s.last);
        ++s.repeats;
        ++s.pictures;
    }

    hand_on(s, picture);
    ++s.pictures;
    s.last = picture;
    s.last_slot = slot;
}

// Maps the oldest read (waiting for its fence) and places its picture.
void take_oldest(State& s) {
    Pending p = s.pending.front();

    s.pending.pop_front();

    if (s.gl.ClientWaitSync(p.fence, kSyncFlushCommandsBit, 1'000'000'000ull) == kWaitFailed) {
        s.gl.DeleteSync(p.fence);
        return;
    }

    s.gl.DeleteSync(p.fence);
    const std::size_t bytes =
        static_cast<std::size_t>(s.width) * static_cast<std::size_t>(s.height) * 4u;
    s.gl.BindBuffer(kPixelPackBuffer, p.buffer);
    const void* mapped =
        s.gl.MapBufferRange(kPixelPackBuffer, 0, static_cast<GLsizeiptr>(bytes), kMapReadBit);

    if (mapped != nullptr) {
        auto picture = std::make_shared<std::vector<std::uint8_t>>(bytes);

        std::memcpy(picture->data(), mapped, bytes);
        s.gl.UnmapBuffer(kPixelPackBuffer);
        place(s, p.slot, picture);
    }
}

void crash_hook() {
    state().encoder.abandon();
}

bool start(State& s, int width, int height) {
    if (!s.gl.load()) {
        log::warn("OPENRAC_VIDEO_DUMP: the context lacks a function the read needs; no video");
        return false;
    }

    s.width = width;
    s.height = height;

    if (!s.encoder.start(*path(), width, height)) {
        log::warn("OPENRAC_VIDEO_DUMP: ffmpeg could not be started (is it on the PATH?); no video");
        return false;
    }

    s.gl.GenFramebuffers(1, &s.framebuffer);
    s.gl.GenRenderbuffers(1, &s.colour);
    s.gl.BindRenderbuffer(kRenderbuffer, s.colour);
    s.gl.RenderbufferStorage(kRenderbuffer, kRgba8, width, height);
    GLint draw = 0;

    s.gl.GetIntegerv(kDrawFramebufferBinding, &draw);
    s.gl.BindFramebuffer(kDrawFramebuffer, s.framebuffer);
    s.gl.FramebufferRenderbuffer(kDrawFramebuffer, kColorAttachment0, kRenderbuffer, s.colour);
    s.gl.BindFramebuffer(kDrawFramebuffer, static_cast<GLuint>(draw));
    GLint pack = 0;

    s.gl.GetIntegerv(kPixelPackBufferBinding, &pack);
    s.gl.GenBuffers(kRing, s.buffers);

    for (GLuint b : s.buffers) {
        s.gl.BindBuffer(kPixelPackBuffer, b);
        s.gl.BufferData(
            kPixelPackBuffer, static_cast<GLsizeiptr>(width) * height * 4, nullptr, kStreamRead
        );
    }

    s.gl.BindBuffer(kPixelPackBuffer, static_cast<GLuint>(pack));
    s.writer = std::thread(write_loop);
    crash::set_report_hook(crash_hook);
    // A program that ends without closing its window still finishes the file.
    std::atexit([] { close(); });
    log::info(
        "OPENRAC_VIDEO_DUMP: {} at {}x{}, 60 fps, h264_nvenc, timeline {}",
        *path(),
        width,
        height,
        g_audio_clock.load()               ? "the sound dump's"
        : env::flag(env::Var::AudioTicked) ? "one frame a tick"
                                           : "the wall clock"
    );

    return true;
}

}  // namespace

bool wanted() {
    epoch();
    return path().has_value();
}

void set_audio_clock(AudioClock clock) {
    g_audio_clock.store(clock);
}

void capture(int width, int height) {
    if (!wanted() || g_closed.load() || width <= 0 || height <= 0) {
        return;
    }

    State& s = state();

    if (s.failed) {
        return;
    }

    if (!s.started) {
        s.started = true;

        if (!start(s, width, height)) {
            s.failed = true;
            return;
        }
    }

    const std::int64_t slot = slot_now(s);

    // The bindings and switches the blit and the read change, put back after.
    GLint read_fb = 0, draw_fb = 0, pack = 0, alignment = 4,
          read_buffer = static_cast<GLint>(kBack);
    s.gl.GetIntegerv(kReadFramebufferBinding, &read_fb);
    s.gl.GetIntegerv(kDrawFramebufferBinding, &draw_fb);
    s.gl.GetIntegerv(kPixelPackBufferBinding, &pack);
    s.gl.GetIntegerv(kPackAlignment, &alignment);
    s.gl.GetIntegerv(kReadBuffer, &read_buffer);
    const bool scissor = s.gl.IsEnabled(kScissorTest) != 0;
    const bool srgb = s.gl.IsEnabled(kFramebufferSrgb) != 0;

    if (scissor) {
        s.gl.Disable(kScissorTest);
    }

    if (srgb) {
        s.gl.Disable(kFramebufferSrgb);
    }

    // The back buffer, upright and at the video's size, into the video's framebuffer.
    s.gl.BindFramebuffer(kReadFramebuffer, 0);
    s.gl.ReadBuffer(kBack);
    s.gl.BindFramebuffer(kDrawFramebuffer, s.framebuffer);
    const bool same = width == s.width && height == s.height;

    s.gl.BlitFramebuffer(
        0, 0, width, height, 0, s.height, s.width, 0, kColorBufferBit, same ? kNearest : kLinear
    );

    // Its read, into the ring's next buffer, behind a fence.
    if (s.pending.size() >= kRing) {
        take_oldest(s);
    }

    s.gl.BindFramebuffer(kReadFramebuffer, s.framebuffer);
    s.gl.ReadBuffer(kColorAttachment0);
    s.gl.PixelStorei(kPackAlignment, 4);
    const GLuint buffer = s.buffers[s.next];

    s.next = (s.next + 1) % kRing;
    s.gl.BindBuffer(kPixelPackBuffer, buffer);
    s.gl.ReadPixels(0, 0, s.width, s.height, kBgra, kUnsignedByte, nullptr);
    s.pending.push_back(Pending{buffer, s.gl.FenceSync(kSyncGpuCommandsComplete, 0), slot});

    // Reads two frames old are done by now: mapped without waiting on the card.
    while (s.pending.size() > kRing - 1) {
        take_oldest(s);
    }

    s.gl.BindBuffer(kPixelPackBuffer, static_cast<GLuint>(pack));
    s.gl.PixelStorei(kPackAlignment, alignment);
    s.gl.BindFramebuffer(kReadFramebuffer, static_cast<GLuint>(read_fb));
    s.gl.BindFramebuffer(kDrawFramebuffer, static_cast<GLuint>(draw_fb));
    s.gl.ReadBuffer(static_cast<GLenum>(read_buffer));

    if (scissor) {
        s.gl.Enable(kScissorTest);
    }

    if (srgb) {
        s.gl.Enable(kFramebufferSrgb);
    }
}

void close() {
    if (g_closed.exchange(true) || !wanted()) {
        return;
    }

    State& s = state();

    if (!s.started || s.failed) {
        return;
    }

    {
        std::lock_guard guard(s.lock);
        s.ending = true;
    }
    s.changed.notify_all();

    if (s.writer.joinable()) {
        s.writer.join();
    }

    s.encoder.finish();
    crash::set_report_hook(nullptr);
    log::info(
        "OPENRAC_VIDEO_DUMP: {} pictures ({} repeated for slots no frame was drawn in), {} waited "
        "for the "
        "encoder",
        s.pictures,
        s.repeats,
        s.waits
    );
}

}  // namespace openrac::platform::video_dump
