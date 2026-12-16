// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors
//
// A run's pad and path in a file (docs/port/DEBUGGING.md, Going anywhere). OPENRAC_RECORD writes
// one; OPENRAC_REPLAY plays its pad back, the same buttons at the same frames, which repeats the
// run where the run is deterministic (OPENRAC_AUDIO_TICKED); OPENRAC_WALK walks through its points
// instead, steering the left stick at the next one, so it gets there however the level's timing
// differs, and a path recorded on one build still walks on the next.
//
// The file is text, a line for each change of the pad and one for each point:
//
//   openrac-play 1 rac2-ntsc 4           the game and the level recorded
//   f 120 bfff 128 128 128 128           from window frame 120, before control: buttons (active
//                                        low), right x y, left x y
//   c 30 ffff 128 128 128 0              the same, 30 frames after control
//   p 45 12.50 80.25 31.00               at 45 frames after control the hero was at x y z
//   w 600                                OPENRAC_WALK waits 600 frames at the point before, the
//                                        stick left alone (written by hand: a fight, a scene)
//   m c 30 12 -3 1                       the mouse a mod read in that frame (c: after control, f:
//                                        a window frame before it): its motion dx dy in pixels and
//                                        whether the window held it (1) or not; a frame with no
//                                        motion and no change has no line. A keyboard and mouse
//                                        that turns the camera itself (Deadlocked's) does it
//                                        outside the pad, so a replay gives the mods this mouse
//                                        instead of the live one

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "common/env.h"
#include "common/log.h"
#include "frontend.h"
#include "game/common/frontend/state.h"
#include "game/common/frontend/test_menu.h"
#include "openrac/game_host.h"

namespace openrac::frontend {
namespace {

// A pad as the game reads it.
struct PadState {
    std::uint16_t buttons = 0xFFFF;
    std::uint8_t analog[4] = {128, 128, 128, 128};

    bool operator==(const PadState& o) const {
        return buttons == o.buttons && std::memcmp(analog, o.analog, sizeof analog) == 0;
    }
};

// A pad held from a frame on.
struct Held {
    bool from_control = false;
    std::int64_t frame = 0;
    PadState pad;
};

// A frame's mouse motion, as the mods read it.
struct Motion {
    bool from_control = false;
    std::int64_t frame = 0;
    float dx = 0.0f, dy = 0.0f;
    int captured = 1;
};

// A point of a walk.
struct Point {
    float x, y, z;
    int wait = 0;
};

// Every this many frames a recording notes where the hero is.
constexpr std::int64_t kPointEvery = 15;
// A walk counts a point reached this near it, in game units.
constexpr float kArrived = 2.0f;
// A hero that came no nearer the point for this many frames jumps twice...
constexpr int kJumpAfter = 45;
// ...and after this many the point is given up, and the walk goes on to the next.
constexpr int kGiveUpAfter = 300;
constexpr std::uint16_t kCross = 0x4000;

// Reads OPENRAC_REPLAY's or OPENRAC_WALK's file.
void read_play(
    const std::string& path,
    std::vector<Held>* pad,
    std::vector<Point>* points,
    std::vector<Motion>* motion = nullptr
) {
    std::ifstream in(path);

    if (!in) {
        log::warn("cannot read {}", path);
        return;
    }

    std::string line;

    while (std::getline(in, line)) {
        std::istringstream row(line);
        std::string kind;
        row >> kind;

        if ((kind == "f" || kind == "c") && pad != nullptr) {
            Held held;
            std::string buttons;
            unsigned a[4]{};
            row >> held.frame >> buttons >> a[0] >> a[1] >> a[2] >> a[3];
            held.from_control = kind == "c";
            held.pad.buttons =
                static_cast<std::uint16_t>(std::strtoul(buttons.c_str(), nullptr, 16));

            for (int i = 0; i < 4; ++i) {
                held.pad.analog[i] = static_cast<std::uint8_t>(a[i]);
            }

            pad->push_back(held);
        } else if (kind == "p" && points != nullptr) {
            std::int64_t frame = 0;
            Point p{};
            row >> frame >> p.x >> p.y >> p.z;
            points->push_back(p);
        } else if (kind == "w" && points != nullptr && !points->empty()) {
            row >> points->back().wait;
        } else if (kind == "m" && motion != nullptr) {
            Motion m;
            std::string from;
            row >> from >> m.frame >> m.dx >> m.dy >> m.captured;
            m.from_control = from == "c";
            motion->push_back(m);
        }
    }

    if (motion != nullptr) {
        log::info("{}: {} frames of mouse motion", path, motion->size());
        return;
    }

    log::info(
        "{}: {} pad changes, {} points", path, pad ? pad->size() : 0, points ? points->size() : 0
    );
}

// OPENRAC_RECORD: the pad's changes and the hero's path, as they happen.
void write_line(std::FILE* file, const std::string& line) {
    std::fwrite(line.data(), 1, line.size(), file);
}

// OPENRAC_RECORD's file, opened by the first line written; null without it.
std::FILE* record_file() {
    static const std::optional<std::string> path = env_string(env::Var::Record);
    static std::FILE* file = nullptr;
    static bool first = true;

    if (path && first) {
        first = false;
        file = std::fopen(path->c_str(), "w");

        if (file == nullptr) {
            log::warn("OPENRAC_RECORD: cannot write {}", *path);
        }
    }

    return file;
}

void record(const PadState& now) {
    static PadState last;
    static std::uint64_t written_frame = ~std::uint64_t{0};
    std::FILE* file = record_file();

    if (file == nullptr || written_frame == g->index) {
        return;
    }

    written_frame = g->index;
    static bool header = false;

    if (!header && g_route.level >= 0) {
        header = true;
        write_line(file, std::format("openrac-play 1 {} {}\n", openrac_game.id, g_route.level));
    }

    const std::int64_t since = since_control();

    if (!(now == last)) {
        last = now;
        write_line(
            file,
            std::format(
                "{} {} {:04x} {} {} {} {}\n",
                since >= 0 ? 'c' : 'f',
                since >= 0 ? since : static_cast<std::int64_t>(g->index),
                static_cast<unsigned>(now.buttons),
                static_cast<unsigned>(now.analog[0]),
                static_cast<unsigned>(now.analog[1]),
                static_cast<unsigned>(now.analog[2]),
                static_cast<unsigned>(now.analog[3])
            )
        );
    }

    float p[3]{}, r[3]{};
    std::int32_t state = 0;

    if (since >= 0 && since % kPointEvery == 0 && openrac_game_hero != nullptr
        && openrac_game_hero(p, r, &state) != 0) {
        write_line(file, std::format("p {} {:.2f} {:.2f} {:.2f}\n", since, p[0], p[1], p[2]));
    }

    std::fflush(file);  // a crash keeps every frame before it
}

// OPENRAC_REPLAY: overrides the pad with the file's, frame by frame.
bool replay(PadState* pad) {
    static const std::optional<std::string> path = env_string(env::Var::Replay);
    static std::vector<Held> held;
    static std::size_t next = 0;
    static PadState now;
    static bool read = false;

    if (!path) {
        return false;
    }

    if (!read) {
        read = true;
        read_play(*path, &held, nullptr);
    }

    const std::int64_t since = since_control();

    while (next < held.size()) {
        const Held& h = held[next];
        const bool due =
            h.from_control ? since >= h.frame : static_cast<std::int64_t>(g->index) >= h.frame;

        if (!due) {
            break;
        }

        now = h.pad;
        ++next;
    }

    *pad = now;
    return true;
}

// OPENRAC_WALK: where the walk is.
struct Walk {
    std::vector<Point> points;
    bool read = false;
    std::size_t next = 0;
    unsigned reached = 0, gave_up = 0;
    float nearest = 0.0f;
    int waited = 0;
    std::int64_t idle_until = -1;
    std::int64_t frame = -1;
    bool steered = false;
    std::uint8_t stick[2] = {128, 128};
    std::uint16_t held = 0xFFFF;
    float forward[2] = {1.0f, 0.0f};
};

Walk g_walk;

// Steers the left stick at the next point of OPENRAC_WALK.
void walk(PadState* pad) {
    static const std::optional<std::string> path = env_string(env::Var::Walk);

    if (!path || since_control() < 0) {
        return;
    }

    if (!g_walk.read) {
        g_walk.read = true;
        read_play(*path, nullptr, &g_walk.points);
    }

    // Steered once a window frame: a game that reads its pad again in the same frame (Up Your
    // Arsenal reads it several times) gets the same stick, and the counts below stay in frames.
    if (since_control() == g_walk.frame) {
        if (g_walk.steered) {
            pad->analog[2] = g_walk.stick[0];
            pad->analog[3] = g_walk.stick[1];
            pad->buttons = static_cast<std::uint16_t>(pad->buttons & g_walk.held);
        }
        return;
    }
    g_walk.frame = since_control();
    g_walk.steered = false;

    float hero[3]{}, rotation[3]{};
    std::int32_t state = 0;

    if (g_walk.next >= g_walk.points.size() || openrac_game_hero == nullptr
        || openrac_game_hero(hero, rotation, &state) == 0) {
        return;
    }

    const Point& target = g_walk.points[g_walk.next];
    const float dx = target.x - hero[0], dy = target.y - hero[1];
    const float distance = std::sqrt(dx * dx + dy * dy);

    // A point with a wait: once reached, the wait runs its window frames however far the hero is
    // pushed (a fight), the stick left alone, and only then does the walk go on. Counted in window
    // frames: a game may read its pad more than once a frame.
    if (target.wait > 0 && g_walk.idle_until < 0 && distance < kArrived) {
        g_walk.idle_until = since_control() + target.wait;
    }

    if (g_walk.idle_until >= 0) {
        if (since_control() < g_walk.idle_until) {
            return;
        }
        ++g_walk.reached;
        ++g_walk.next;
        g_walk.waited = 0;
        g_walk.idle_until = -1;
        return;
    }

    if (distance < kArrived) {
        ++g_walk.reached;
    } else if (g_walk.waited >= kGiveUpAfter) {
        ++g_walk.gave_up;
        log::info(
            "walk: point {} ({:.1f} {:.1f} {:.1f}) given up, {:.1f} away, {} frames after control",
            g_walk.next,
            target.x,
            target.y,
            target.z,
            distance,
            since_control()
        );
    } else {
        if (g_walk.waited == 0 || distance < g_walk.nearest - 0.25f) {
            g_walk.nearest = distance;
            g_walk.waited = 1;
        } else {
            ++g_walk.waited;
        }

        // The left stick is relative to the camera: up its forward, right its right.
        const float ux = dx / distance, uy = dy / distance;
        const float fx = g_walk.forward[0], fy = g_walk.forward[1];
        const float ahead = ux * fx + uy * fy, across = ux * fy - uy * fx;
        pad->analog[2] =
            static_cast<std::uint8_t>(std::clamp(128.0f + across * 127.0f, 0.0f, 255.0f));
        pad->analog[3] =
            static_cast<std::uint8_t>(std::clamp(128.0f - ahead * 127.0f, 0.0f, 255.0f));

        // A full jump (Cross held, as a player holds it for the full height), then Cross again in
        // the air: a double jump onto a step one jump does not reach.
        const int phase = g_walk.waited % kJumpAfter;
        g_walk.held = 0xFFFF;
        if (g_walk.waited > kJumpAfter && (phase < 12 || (phase >= 20 && phase < 32))) {
            g_walk.held = static_cast<std::uint16_t>(~kCross);
            pad->buttons = static_cast<std::uint16_t>(pad->buttons & ~kCross);
        }
        g_walk.steered = true;
        g_walk.stick[0] = pad->analog[2];
        g_walk.stick[1] = pad->analog[3];

        return;
    }

    ++g_walk.next;
    g_walk.waited = 0;
    g_walk.idle_until = -1;
}

}  // namespace

void scripted_pad(std::uint16_t& buttons, std::uint8_t analog[4]) {
    PadState now;
    now.buttons = buttons;
    std::memcpy(now.analog, analog, sizeof now.analog);
    replay(&now);
    walk(&now);
    record(now);
    buttons = now.buttons;
    std::memcpy(analog, now.analog, sizeof now.analog);
}

void mouse_motion(float* dx, float* dy, std::uint8_t* captured) {
    static const std::optional<std::string> replaying = env_string(env::Var::Replay);
    // Read again in the same frame (a mod and a mod's script), the frame's mouse again.
    static std::uint64_t frame = ~std::uint64_t{0};
    static float now_dx = 0.0f, now_dy = 0.0f;
    static std::uint8_t now_captured = 0;

    if (g->index == frame) {
        if (replaying) {
            *dx = now_dx;
            *dy = now_dy;
            *captured = now_captured;
        }
        return;
    }
    frame = g->index;
    const std::int64_t since = since_control();

    if (replaying) {
        static std::vector<Motion> motion;
        static std::size_t next = 0;
        static bool read = false;

        if (!read) {
            read = true;
            read_play(*replaying, nullptr, nullptr, &motion);
        }

        // This frame's motion (none when the file has none for it) and the hold the file last
        // gave; the live mouse is left out.
        now_dx = now_dy = 0.0f;
        while (next < motion.size()) {
            const Motion& m = motion[next];
            const std::int64_t at = m.from_control ? since : static_cast<std::int64_t>(g->index);
            if (at < m.frame || (m.from_control && since < 0)) {
                break;
            }
            if (at == m.frame) {
                now_dx += m.dx;
                now_dy += m.dy;
            }
            now_captured = static_cast<std::uint8_t>(m.captured != 0);
            ++next;
        }
        *dx = now_dx;
        *dy = now_dy;
        *captured = now_captured;
    }

    // Recorded as the mods get it (a replay recorded again writes the same lines).
    static std::uint8_t last_captured = 0;
    std::FILE* file = record_file();

    if (file != nullptr && (*dx != 0.0f || *dy != 0.0f || *captured != last_captured)) {
        last_captured = *captured;
        write_line(
            file,
            std::format(
                "m {} {} {} {} {}\n",
                since >= 0 ? 'c' : 'f',
                since >= 0 ? since : static_cast<std::int64_t>(g->index),
                *dx,
                *dy,
                static_cast<unsigned>(*captured != 0)
            )
        );
    }
}

void scripted_pad_after_mods(int port, std::uint8_t* report, int size) {
    // The report's layout (pad_report.h): buttons (2 bytes), right x y, left x y, 12 pressures.
    constexpr int kReport = 18;
    constexpr unsigned kPressureBit[12] = {5, 7, 4, 6, 12, 13, 14, 15, 10, 11, 8, 9};

    if (port != 0 || size < kReport) {
        return;
    }

    std::uint16_t buttons = static_cast<std::uint16_t>(report[0] | (report[1] << 8));
    std::uint8_t analog[4];
    std::memcpy(analog, report + 2, sizeof analog);
    const std::uint16_t was = buttons;
    std::uint8_t was_analog[4];
    std::memcpy(was_analog, analog, sizeof was_analog);
    // Keyboard and mouse can add Start or Cross after the frontend filtered the pad.
    // While waiting for period or navigating Load Game / Planet Select, keep only the
    // menu's scripted input. Record the resulting pad and update pressures below.
    test_menu::filter_pad(buttons, analog, g->index);
    scripted_pad(buttons, analog);

    if (buttons == was && std::memcmp(analog, was_analog, sizeof analog) == 0) {
        return;
    }

    report[0] = static_cast<std::uint8_t>(buttons);
    report[1] = static_cast<std::uint8_t>(buttons >> 8);
    std::memcpy(report + 2, analog, sizeof analog);

    // A button of the scripted pad is pressed hard, as a pad's pressed button reads.
    for (int n = 0; n < 12; ++n) {
        report[6 + n] = ((buttons >> kPressureBit[n]) & 1) != 0 ? 0 : 0xFF;
    }
}

void scripted_view(const float forward[3]) {
    const float length = std::sqrt(forward[0] * forward[0] + forward[1] * forward[1]);

    if (length > 0.001f) {
        g_walk.forward[0] = forward[0] / length;
        g_walk.forward[1] = forward[1] / length;
    }
}

std::string walk_state() {
    if (!g_walk.read) {
        return "null";
    }

    return std::format(
        "{{\"points\":{},\"reached\":{},\"gave_up\":{},\"next\":{}}}",
        g_walk.points.size(),
        g_walk.reached,
        g_walk.gave_up,
        g_walk.next
    );
}

}  // namespace openrac::frontend
