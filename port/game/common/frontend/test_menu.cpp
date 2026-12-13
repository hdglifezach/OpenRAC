// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors

#include "game/common/frontend/test_menu.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include "common/log.h"
#include "debug_overlay.h"
#include "frontend.h"
#include "mods.h"
#include "openrac/host_env.h"
#include "renderer/ui/canvas.h"
#include "renderer/ui/picture_blit.h"
#include "openrac/test_menu_host.h"

extern "C" int openrac_turbo;  // program/vsync.cpp

namespace openrac::frontend::test_menu {

namespace {

constexpr int kSwitches = 4;  // God mode, Infinite ammo, Kill all enemies, Save state (F8)
constexpr int kVisibleRows = 20;

struct Scripted {
    std::uint64_t at = 0;
    SDL_Keycode key = SDLK_UNKNOWN;
    SDL_Scancode code = SDL_SCANCODE_UNKNOWN;
};

struct State {
    bool open = false;
    int page = 0;   // 0: places and switches, 1: the place's challenges
    int cursor = 0; // on page 0
    int place = 0;  // page 1's place
    int pick = 0;   // on page 1
    bool god = false, ammo = false;
    int start_place = -1, start_challenge = -1;  // a start for the next tick
    bool save_wanted = false;
    bool kill_wanted = false;
    bool select_held = false;  // a pad's Select (Back), for Select+R1
    // The fast load (OPENRAC_TEST_MENU_QUICK): waiting for '.', then the Load Game presses from
    // quick_from (window frames) with the game fast-forwarded until the pick's level is in.
    bool quick_wait = false, quick_active = false, quick_asked = false;
    // A dread pick's route on Planet Select (planet row, its CHALLENGES page, RESET? YES, the panel).
    int route_row = -1;
    std::uint64_t route_from = 0;
    std::uint64_t quick_from = 0, last_frame = 0;
    std::chrono::steady_clock::time_point quick_started;
    // The key that closed the menu: the game stays held until it is let go, so the game never
    // sees it (L is the right stick's right in the port's own keys, Enter and Esc are buttons).
    SDL_Scancode closed_by = SDL_SCANCODE_UNKNOWN;
    std::string line;          // the last thing done, under the lists
    std::uint64_t clock = 0;   // ticks plus held pictures, for OPENRAC_TEST_MENU_KEYS
    std::vector<Scripted> script;
    std::size_t script_next = 0;
    bool script_read = false;
    renderer::ui::PictureBlit blit;
};

State s;

std::string own_keys();

const openrac_test_menu_game* game() {
    return openrac_game_test_menu;
}

bool no_pause() {
    static const bool v = [] {
        const char* e = openrac_env_string("OPENRAC_TEST_MENU_NOPAUSE");
        return e != nullptr && e[0] != '\0' && e[0] != '0';
    }();
    return v;
}

std::pair<SDL_Keycode, SDL_Scancode> key_named(const std::string& name) {
    if (name == "l") return {SDLK_L, SDL_SCANCODE_L};
    if (name == "period" || name == ".") return {SDLK_PERIOD, SDL_SCANCODE_PERIOD};
    if (name == "up") return {SDLK_UP, SDL_SCANCODE_UP};
    if (name == "down") return {SDLK_DOWN, SDL_SCANCODE_DOWN};
    if (name == "left") return {SDLK_LEFT, SDL_SCANCODE_LEFT};
    if (name == "right") return {SDLK_RIGHT, SDL_SCANCODE_RIGHT};
    if (name == "enter") return {SDLK_RETURN, SDL_SCANCODE_RETURN};
    if (name == "esc") return {SDLK_ESCAPE, SDL_SCANCODE_ESCAPE};
    if (name == "g") return {SDLK_G, SDL_SCANCODE_G};
    if (name == "i") return {SDLK_I, SDL_SCANCODE_I};
    return {SDLK_UNKNOWN, SDL_SCANCODE_UNKNOWN};
}

// OPENRAC_TEST_MENU_KEYS="CLOCK:KEY,CLOCK:KEY": read once.
void read_script() {
    if (s.script_read) {
        return;
    }
    s.script_read = true;
    const std::string all = own_keys();
    if (all.empty()) {
        return;
    }
    std::size_t at = 0;
    while (at < all.size()) {
        std::size_t end = all.find(',', at);
        if (end == std::string::npos) {
            end = all.size();
        }
        const std::string item = all.substr(at, end - at);
        const std::size_t colon = item.find(':');
        if (colon != std::string::npos) {
            const auto [key, code] = key_named(item.substr(colon + 1));
            if (key != SDLK_UNKNOWN) {
                s.script.push_back({std::strtoull(item.c_str(), nullptr, 10), key, code});
            }
        }
        at = end + 1;
    }
    std::stable_sort(s.script.begin(), s.script.end(), [](const Scripted& a, const Scripted& b) {
        return a.at < b.at;
    });
}

// The clock moves on; the scripted presses that are due go into the window's events.
void advance_clock() {
    read_script();
    ++s.clock;
    while (s.script_next < s.script.size() && s.script[s.script_next].at <= s.clock) {
        const Scripted& k = s.script[s.script_next++];
        SDL_Event e;
        SDL_zero(e);
        e.type = SDL_EVENT_KEY_DOWN;
        e.key.key = k.key;
        e.key.scancode = k.code;
        e.key.down = true;
        SDL_PushEvent(&e);
        e.type = SDL_EVENT_KEY_UP;
        e.key.down = false;
        SDL_PushEvent(&e);
        log::info("test menu: scripted key {} at clock {}", SDL_GetKeyName(k.key), s.clock);
    }
}

int page0_rows() {
    return game()->places + kSwitches;
}

int page1_rows() {
    return game()->challenges(s.place) + 1;  // the challenges, then Back
}

void set_open(bool open) {
    s.open = open;
    if (open) {
        s.page = 0;
    }
    log::info("test menu: {}", open ? "opened" : "closed");
}

void toggle_god() {
    s.god = !s.god;
    s.line = s.god ? "God mode on" : "God mode off";
    log::info("test menu: {}", s.line);
}

void toggle_ammo() {
    s.ammo = !s.ammo;
    s.line = s.ammo ? "Infinite ammo on" : "Infinite ammo off";
    log::info("test menu: {}", s.line);
}

// The menu's own scripted keys: OPENRAC_TEST_MENU_KEYS up to its first '|' (the rest is the next
// process's, when the menu starts the game again).
std::string own_keys() {
    const char* v = openrac_env_string("OPENRAC_TEST_MENU_KEYS");
    if (v == nullptr) {
        return {};
    }
    const std::string all(v);
    return all.substr(0, all.find('|'));
}

// Starts the game again with the same command line and OPENRAC_TEST_MENU_START, then closes this
// one (an ordinary close): a level cannot be left safely from the menu, the front end can.
bool restart_with(int place, int challenge) {
#ifdef _WIN32
    // The player's save (owner 2026-12-12: the restart lost his weapons and unlocks): with
    // OPENRAC_TEST_MENU_SLOT=N (the slot his launcher plays, 1-5) the new game loads that slot from
    // the card by the main menu's presses, as the save-card launchers do (Title Cross f700, Single
    // Player Cross f900 with Load preselected, Down for each slot past the first, Cross on the slot
    // f1180, Cross to load f1300; movies skipped), and the pick replaces the level the save asks for.
    const char* slot_text = openrac_env_string("OPENRAC_TEST_MENU_SLOT");
    const int slot = slot_text != nullptr ? static_cast<int>(std::strtol(slot_text, nullptr, 10)) : 0;
    const std::string start = std::to_string(place) + ":" + std::to_string(challenge) + ":"
                              + (s.god ? "1" : "0") + ":" + (s.ammo ? "1" : "0") + ":"
                              + std::to_string(slot);
    SetEnvironmentVariableA("OPENRAC_TEST_MENU_START", start.c_str());
    // What would act again in the new process: a warp, scripted presses, states to load or save.
    for (const char* name : {"OPENRAC_RAC4_NEXT", "OPENRAC_PRESS", "OPENRAC_SAVESTATE_LOAD",
                             "OPENRAC_SAVESTATE_SAVE", "OPENRAC_DEBUG_MENU"}) {
        SetEnvironmentVariableA(name, nullptr);
    }
    std::wstring line = GetCommandLineW();
    if (slot >= 1 && slot <= 5) {
        std::string press = "700:4000:10,900:4000:10";
        for (int i = 1; i < slot; ++i) {
            press += "," + std::to_string(1100 + 20 * (i - 1)) + ":0040:8";
        }
        press += ",1180:4000:10,1300:4000:10";
        SetEnvironmentVariableA("OPENRAC_PRESS", press.c_str());
        if (line.find(L"--skip-movies") == std::wstring::npos) {
            line += L" --skip-movies";  // the presses' frames are the menu's without the movies
        }
    }
    if (const char* keys = openrac_env_string("OPENRAC_TEST_MENU_KEYS"); keys != nullptr) {
        const std::string all(keys);
        const std::size_t bar = all.find('|');
        const std::string rest = bar == std::string::npos ? std::string() : all.substr(bar + 1);
        SetEnvironmentVariableA("OPENRAC_TEST_MENU_KEYS", rest.empty() ? nullptr : rest.c_str());
    }
    STARTUPINFOW si{};
    si.cb = sizeof si;
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    PROCESS_INFORMATION pi{};
    // Out of this process's job, if it is in one (a launcher's, a remote shell's): a job that closes
    // with this process would take the new one with it. A job that allows no breakaway refuses it.
    if (!CreateProcessW(nullptr, line.data(), nullptr, nullptr, TRUE, CREATE_BREAKAWAY_FROM_JOB,
                        nullptr, nullptr, &si, &pi)
        && !CreateProcessW(nullptr, line.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr, &si, &pi)) {
        log::error("test menu: could not start the game again (error {})", GetLastError());
        return false;
    }
    log::info(
        "test menu: started the game again (process {}) for {}; closing this one",
        pi.dwProcessId,
        start
    );
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    SDL_Event quit;
    SDL_zero(quit);
    quit.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&quit);
    return true;
#else
    (void)place;
    (void)challenge;
    return false;
#endif
}

// OPENRAC_TEST_MENU_START=PLACE:CHALLENGE:GOD:AMMO, once the front end runs (the clock at 100, as
// OPENRAC_RAC4_NEXT=100:LEVEL warps).
void start_from_env() {
    static bool done = false;
    if (done || s.clock < 100) {
        return;
    }
    done = true;
    const char* v = openrac_env_string("OPENRAC_TEST_MENU_START");
    if (v == nullptr || *v == '\0') {
        return;
    }
    int f[5] = {-1, -1, 0, 0, 0};
    const char* at = v;
    for (int i = 0; i < 5 && at != nullptr && *at != '\0'; ++i) {
        f[i] = static_cast<int>(std::strtol(at, nullptr, 10));
        at = std::strchr(at, ':');
        at = at != nullptr ? at + 1 : nullptr;
    }
    s.god = f[2] != 0;
    s.ammo = f[3] != 0;
    if (f[0] >= 0 && f[1] >= 0 && f[4] >= 1 && game()->start_after_load != nullptr) {
        // The save loads by the presses; the pick is made as the front end leaves for its level.
        game()->start_after_load(f[0], f[1]);
        log::info("test menu: OPENRAC_TEST_MENU_START {} (after the card's slot {} loads)", v, f[4]);
    } else if (f[0] >= 0 && f[1] >= 0) {
        s.start_place = f[0];
        s.start_challenge = f[1];
        log::info("test menu: OPENRAC_TEST_MENU_START {}", v);
    }
}

void ask_kill() {
    if (game()->kill_all == nullptr) {
        s.line = "Kill all enemies is not there for this game";
        return;
    }
    s.kill_wanted = true;
    s.line = "Kill all enemies";
    set_open(false);
}

// OPENRAC_TEST_KILL_ALL=FRAME[,FRAME...] or every:N[@START]: due at window frame `frame`?
bool kill_due(std::uint64_t frame) {
    static bool read = false;
    static std::vector<std::uint64_t> frames;
    static std::uint64_t every = 0, from = 0;
    if (!read) {
        read = true;
        const char* v = openrac_env_string("OPENRAC_TEST_KILL_ALL");
        const std::string all = v != nullptr ? v : "";
        if (all.rfind("every:", 0) == 0) {
            every = std::strtoull(all.c_str() + 6, nullptr, 10);
            const std::size_t at = all.find('@');
            from = at != std::string::npos ? std::strtoull(all.c_str() + at + 1, nullptr, 10) : every;
        } else {
            std::size_t at = 0;
            while (at < all.size()) {
                frames.push_back(std::strtoull(all.c_str() + at, nullptr, 10));
                const std::size_t comma = all.find(',', at);
                at = comma == std::string::npos ? all.size() : comma + 1;
            }
        }
    }
    if (every > 0) {
        return frame >= from && (frame - from) % every == 0;
    }
    return std::find(frames.begin(), frames.end(), frame) != frames.end();
}

void ask_save() {
    if (!mods::hotkey_savestate_enabled()) {
        s.line = "Save state needs OPENRAC_SAVESTATE_HOTKEY_DIR";
        return;
    }
    s.save_wanted = true;
    s.line = "Save state asked for (written at the next tick)";
    set_open(false);
}

void choose() {
    if (s.page == 0) {
        const int places = game()->places;
        if (s.cursor < places) {
            if (game()->challenges(s.cursor) <= 0) {
                const char* note = game()->place_note(s.cursor);
                s.line = std::string(game()->place_name(s.cursor)) + ": "
                         + (note != nullptr ? note : "nothing to start");
                return;
            }
            s.place = s.cursor;
            s.pick = 0;
            s.page = 1;
            return;
        }
        switch (s.cursor - places) {
            case 0: toggle_god(); return;
            case 1: toggle_ammo(); return;
            case 2: ask_kill(); return;
            default: ask_save(); return;
        }
    }
    if (s.pick >= game()->challenges(s.place)) {
        s.page = 0;  // Back
        return;
    }
    s.start_place = s.place;
    s.start_challenge = s.pick;
    set_open(false);
}

void back() {
    if (s.page == 1) {
        s.page = 0;
    } else {
        set_open(false);
    }
}

void move(int by) {
    if (s.page == 0) {
        const int n = page0_rows();
        s.cursor = (s.cursor + by + n) % n;
    } else {
        const int n = page1_rows();
        s.pick = (s.pick + by + n) % n;
    }
}

bool open_chord(const SDL_Event& e) {
    if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.scancode == SDL_SCANCODE_L) {
        return true;
    }
    return e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN
           && e.gbutton.button == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER && s.select_held;
}

// ---- Drawing: a picture made on the CPU in the chip's 512 x 448 pixels, blitted over the frame ----

using renderer::ui::rgba;

constexpr std::uint32_t kNavy = rgba(10, 12, 28);
constexpr std::uint32_t kFrame = rgba(240, 200, 60);
constexpr std::uint32_t kText = rgba(170, 200, 255);
constexpr std::uint32_t kGrey = rgba(110, 110, 130);
constexpr std::uint32_t kSelected = rgba(255, 255, 80);
constexpr std::uint32_t kTitle = rgba(255, 255, 255);
constexpr std::uint32_t kHint = rgba(150, 150, 170);
constexpr std::uint32_t kOn = rgba(90, 230, 110);
constexpr std::uint32_t kDread = rgba(255, 140, 90);

constexpr int kRow = 11;
constexpr int kWidth = 330;

renderer::ui::Canvas make_picture() {
    const openrac_test_menu_game& g = *game();
    const int rows = s.page == 0 ? page0_rows() : page1_rows();
    const int shown = std::min(rows, kVisibleRows);
    const int height = 34 + shown * kRow + 30;
    renderer::ui::Canvas p(kWidth, height, kFrame);
    p.fill(2, 2, p.width() - 4, p.height() - 4, kNavy);
    const std::string title = s.page == 0 ? "TEST MENU: PICK A PLANET"
                                          : std::string("TEST MENU: ") + g.place_name(s.place);
    p.draw_text(10, 9, title, kTitle);
    p.fill(8, 21, p.width() - 16, 1, kFrame);
    const int cursor = s.page == 0 ? s.cursor : s.pick;
    const int first = (cursor / kVisibleRows) * kVisibleRows;
    const int end = std::min(first + kVisibleRows, rows);
    for (int i = first; i < end; ++i) {
        const int y = 28 + (i - first) * kRow;
        const bool sel = i == cursor;
        if (sel) {
            p.fill(6, y - 2, p.width() - 12, kRow, rgba(40, 44, 90));
            p.draw_text(10, y, ">", kSelected);
        }
        std::string text;
        std::uint32_t colour = kText;
        if (s.page == 0) {
            if (i < g.places) {
                text = g.place_name(i);
                if (g.challenges(i) <= 0) {
                    const char* note = g.place_note(i);
                    text += note != nullptr ? std::string("  (") + note + ")" : "";
                    colour = kGrey;
                }
            } else {
                const int k = i - g.places;
                if (k == 0) {
                    text = std::string("God mode: ") + (s.god ? "ON" : "off") + "   [G]";
                    colour = s.god ? kOn : kText;
                } else if (k == 1) {
                    text = std::string("Infinite ammo: ") + (s.ammo ? "ON" : "off") + "   [I]";
                    colour = s.ammo ? kOn : kText;
                } else if (k == 2) {
                    text = "Kill all enemies   [B]";
                } else {
                    text = "Save state   [F8]";
                }
                if (k == 0) {
                    p.fill(8, y - 3, p.width() - 16, 1, kGrey);
                }
            }
        } else {
            if (i < g.challenges(s.place)) {
                const std::string kind = g.challenge_kind(s.place, i);
                text = std::to_string(i + 1) + ". " + g.challenge_name(s.place, i);
                if (kind == "dread") {
                    text += "  (dread)";
                    colour = kDread;
                } else if (kind == "finale") {
                    text += "  (finale)";
                }
            } else {
                text = "< Back";
                colour = kHint;
            }
        }
        p.draw_text(20, y, text, sel ? kSelected : colour);
    }
    if (!s.line.empty()) {
        p.draw_text(10, p.height() - 24, s.line, kOn);
    }
    p.draw_text(10, p.height() - 12, "ENTER/X PICK   ESC/O BACK   L CLOSES", kHint);
    return p;
}

}  // namespace

bool enabled() {
    return game() != nullptr && game()->places > 0;
}

void filter_pad(std::uint16_t& buttons, std::uint8_t analog[4], std::uint64_t frame) {
    if (s.route_row >= 0) {
        // The dread pick on Planet Select: Down to the planet's row, Cross (its CHALLENGES page opens on
        // the pick), Cross (RESET CHALLENGE?), Right + Cross (YES), Cross (the challenge's panel).
        buttons = 0xFFFF;
        analog[0] = analog[1] = analog[2] = analog[3] = 128;
        if (frame < s.route_from) {
            return;
        }
        const std::uint64_t t = frame - s.route_from;
        const std::uint64_t downs = 20 * static_cast<std::uint64_t>(s.route_row);
        auto held = [&](std::uint64_t at, std::uint64_t len) { return t >= at && t < at + len; };
        for (int i = 0; i < s.route_row; ++i) {
            if (held(20 * static_cast<std::uint64_t>(i), 8)) {
                buttons = static_cast<std::uint16_t>(buttons & ~0x0040);  // Down
            }
        }
        if (held(downs + 40, 8) || held(downs + 240, 8) || held(downs + 400, 8) || held(downs + 600, 8)) {
            buttons = static_cast<std::uint16_t>(buttons & ~0x4000);  // Cross
        }
        if (held(downs + 340, 8)) {
            buttons = static_cast<std::uint16_t>(buttons & ~0x0020);  // Right
        }
        return;
    }
    if (!s.quick_active && !s.quick_wait) {
        return;
    }
    // The player's input waits (while the title waits for '.', and through the fast part).
    buttons = 0xFFFF;
    analog[0] = analog[1] = analog[2] = analog[3] = 128;
    if (!s.quick_active || frame < s.quick_from) {
        return;
    }
    const char* slot_text = openrac_env_string("OPENRAC_TEST_MENU_SLOT");
    const int slot = slot_text != nullptr ? static_cast<int>(std::strtol(slot_text, nullptr, 10)) : 1;
    const std::uint64_t t = frame - s.quick_from;
    constexpr std::uint16_t kCross = 0x4000, kDown = 0x0040;
    // Title Cross, Single Player Cross (Load preselected), Down per slot past the first, the slot, load.
    auto held = [&](std::uint64_t at, std::uint64_t len) { return t >= at && t < at + len; };
    if (held(0, 10) || held(200, 10) || held(480, 10) || held(600, 10)) {
        buttons = static_cast<std::uint16_t>(buttons & ~kCross);
    }
    for (int i = 1; i < slot; ++i) {
        if (held(400 + 20 * static_cast<std::uint64_t>(i - 1), 8)) {
            buttons = static_cast<std::uint16_t>(buttons & ~kDown);
        }
    }
}

bool holding() {
    if (no_pause()) {
        return false;
    }
    if (!s.open && s.closed_by != SDL_SCANCODE_UNKNOWN) {
        const bool* keys = SDL_GetKeyboardState(nullptr);
        if (keys != nullptr && keys[s.closed_by]) {
            return true;
        }
        s.closed_by = SDL_SCANCODE_UNKNOWN;
    }
    return s.open;
}

bool event(const SDL_Event& e) {
    if (!enabled()) {
        return false;
    }
    if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_BACK) {
        s.select_held = true;
    } else if (e.type == SDL_EVENT_GAMEPAD_BUTTON_UP
               && e.gbutton.button == SDL_GAMEPAD_BUTTON_BACK) {
        s.select_held = false;
    }
    if (s.quick_wait && e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat
        && e.key.scancode == SDL_SCANCODE_PERIOD) {
        s.quick_wait = false;
        s.quick_asked = true;  // started at the next tick (update), from its frame
        return true;
    }
    if (!s.open) {
        if (open_chord(e)) {
            set_open(true);
            return true;
        }
        if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.scancode == SDL_SCANCODE_B
            && game()->kill_all != nullptr) {
            s.kill_wanted = true;  // B: Kill all enemies without opening the menu
            return true;
        }
        return false;
    }
    // Open: releases still go to the game (a button let go stays let go); presses are the menu's.
    if (e.type == SDL_EVENT_KEY_DOWN) {
        if (e.key.scancode == SDL_SCANCODE_L) {
            if (!e.key.repeat) {
                set_open(false);
                s.closed_by = SDL_SCANCODE_L;
            }
            return true;
        }
        switch (e.key.key) {
            case SDLK_UP: move(-1); break;
            case SDLK_DOWN: move(1); break;
            case SDLK_PAGEUP: move(-5); break;
            case SDLK_PAGEDOWN: move(5); break;
            case SDLK_RETURN:
            case SDLK_KP_ENTER:
            case SDLK_SPACE:
            case SDLK_RIGHT:
                if (!e.key.repeat) choose();
                break;
            case SDLK_ESCAPE:
            case SDLK_BACKSPACE:
            case SDLK_LEFT:
                if (!e.key.repeat) back();
                break;
            case SDLK_G:
                if (!e.key.repeat) toggle_god();
                break;
            case SDLK_I:
                if (!e.key.repeat) toggle_ammo();
                break;
            case SDLK_F8:
                if (!e.key.repeat) ask_save();
                break;
            case SDLK_B:
                if (!e.key.repeat) ask_kill();
                break;
            default: break;
        }
        if (!s.open) {
            s.closed_by = e.key.scancode;
        }
        return true;
    }
    if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        switch (e.gbutton.button) {
            case SDL_GAMEPAD_BUTTON_DPAD_UP: move(-1); break;
            case SDL_GAMEPAD_BUTTON_DPAD_DOWN: move(1); break;
            case SDL_GAMEPAD_BUTTON_SOUTH:
            case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: choose(); break;
            case SDL_GAMEPAD_BUTTON_EAST:
            case SDL_GAMEPAD_BUTTON_DPAD_LEFT: back(); break;
            case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
                if (s.select_held) set_open(false);
                break;
            case SDL_GAMEPAD_BUTTON_START: set_open(false); break;
            default: break;
        }
        return true;
    }
    return false;
}

void update(std::uint64_t frame) {
    if (!enabled()) {
        return;
    }
    s.last_frame = frame;
    {
        static bool read = false;
        if (!read) {
            read = true;
            const char* q = openrac_env_string("OPENRAC_TEST_MENU_QUICK");
            s.quick_wait = q != nullptr && q[0] != '\0' && q[0] != '0';
            if (s.quick_wait) {
                log::info("test menu: waiting for '.' to load the save and go to the challenge");
                debug_overlay::notify({.id = "test_menu_quick", .title = "Press . (period) to start the challenge",
                                       .seconds = 0.0});
            }
        }
    }
    // The game reached a level without '.' (the player started the challenge through the menus): no fast load to
    // wait for, and the toast goes.
    if (s.quick_wait && frame > 700 && game()->loading != nullptr && game()->loading() == 0) {
        s.quick_wait = false;
        openrac_turbo = 0;
        debug_overlay::dismiss("test_menu_quick");
        log::info("test menu: in a level at frame {} without '.': no fast load", frame);
    }
    if (s.quick_wait && !s.quick_active) {
        // The boot to the title (movies skipped) fast-forwarded too: the title is up at about frame 650.
        openrac_turbo = frame < 650 ? 1 : 0;
    }
    if (s.quick_asked) {
        s.quick_asked = false;
        // The title takes Cross from about frame 700 (movies skipped), as the save-card launchers'.
        s.quick_from = std::max<std::uint64_t>(frame + 2, 700);
        s.quick_active = true;
        s.quick_started = std::chrono::steady_clock::now();
        openrac_turbo = 1;
        debug_overlay::dismiss("test_menu_quick");
        log::info("test menu: '.' at frame {}: fast load from frame {}", frame, s.quick_from);
    }
    if (s.route_row < 0 && s.route_from == 0 && game()->planet_select_row != nullptr) {
        const int row = game()->planet_select_row();
        if (row >= 0) {
            s.route_row = row;
            s.route_from = frame + 30;
            openrac_turbo = 1;
            log::info("test menu: Planet Select route (row {}) from frame {}", row, s.route_from);
        }
    }
    if (s.route_row >= 0 && frame > s.route_from + 20 * static_cast<std::uint64_t>(s.route_row) + 700) {
        log::info("test menu: Planet Select route done at frame {}", frame);
        s.route_row = -1;
        openrac_turbo = 0;
    }
    if (s.quick_active) {
        const bool presses_done = frame > s.quick_from + 700;
        const bool still = game()->loading != nullptr && game()->loading() != 0;
        if ((presses_done && !still) || frame > s.quick_from + 12000) {
            s.quick_active = false;
            openrac_turbo = 0;
            const double seconds =
                std::chrono::duration<double>(std::chrono::steady_clock::now() - s.quick_started).count();
            log::info("test menu: fast load done at frame {} in {:.1f} s", frame, seconds);
        }
    }
    if (kill_due(frame) && game()->kill_all != nullptr) {
        s.kill_wanted = true;
        log::info("test menu: OPENRAC_TEST_KILL_ALL at frame {}", frame);
    }
    if (s.kill_wanted) {
        s.kill_wanted = false;
        game()->kill_all();
        debug_overlay::notify({.id = "test_menu", .title = "Kill all enemies", .seconds = 2.0});
    }
    advance_clock();
    start_from_env();
    if (s.start_place >= 0) {
        const int place = s.start_place, challenge = s.start_challenge;
        s.start_place = s.start_challenge = -1;
        const std::string what = std::string(game()->place_name(place)) + ": "
                                 + game()->challenge_name(place, challenge);
        const int answer = game()->start(place, challenge);
        if (answer == 2) {
            s.line = "Restarting the game for " + what;
            log::info("test menu: {}", s.line);
            if (restart_with(place, challenge)) {
                return;
            }
        }
        s.line = answer == 1   ? "Sent to " + what
                 : answer == 3 ? "Sent to " + std::string(game()->place_name(place))
                                     + ": pick it in Pause > CHALLENGES"
                               : "Cannot start now: " + what;
        log::info("test menu: {}", s.line);
        debug_overlay::notify({.id = "test_menu", .title = s.line, .seconds = 4.0});
    }
    if (s.save_wanted) {
        s.save_wanted = false;
        mods::request_hotkey_savestate();
        log::info("test menu: save state asked for");
    }
    game()->tick(s.god ? 1 : 0, s.ammo ? 1 : 0);
}

void held_picture() {
    if (enabled()) {
        advance_clock();
    }
}

void draw(unsigned framebuffer, int width, int height) {
    if (!s.open || !enabled() || width <= 0 || height <= 0) {
        return;
    }
    const renderer::ui::Canvas p = make_picture();
    const float sx = static_cast<float>(width) / 512.0f;
    const float sy = static_cast<float>(height) / 448.0f;
    const int w = static_cast<int>(static_cast<float>(p.width()) * sx);
    const int h = static_cast<int>(static_cast<float>(p.height()) * sy);
    const renderer::ui::PictureRect centred{(width - w) / 2, (height - h) / 2, w, h};
    run_graphics([&] { s.blit.draw(framebuffer, {p.pixels(), p.width(), p.height()}, centred); });
}

void release() {
    s.blit.release();
}

}  // namespace openrac::frontend::test_menu
