// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors
//
// Keyboard and mouse for Ratchet: Deadlocked (NTSC-U), built into the port (keyboard_mouse.h).
// Uses the shared settings, binds, key-to-stick, mouse-to-right-stick, quick-select ring,
// menu direction repeat, latch, and pad report merging from game/common/keyboard_mouse/
// (core.hpp, kbm.hpp), with Deadlocked's Lock-Strafe button mapping and level-0 menu detection.

#include "keyboard_mouse.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <string>

#include "game/common/keyboard_mouse/core.hpp"
#include "openrac/game_host.h"
#include "openrac/keys.h"
#include "openrac/mod.hpp"

namespace {

using kbm::Action;
using kbm::Context;

constexpr std::uint32_t kNoTick = 0xFFFFFFFFu;
constexpr float kTicksPerSecond = 60.0f;

// The player's state word (the Battledome bolt crank's, measured: 55 while Ratchet holds the bolt
// with his wrench, 22 when a hit knocks him off it). The bolt turns as the left stick goes round,
// at most 0.062 rad a tick, and needs 3.5 turns in one hold.
constexpr std::uint32_t kPlayerState = 0x2304D0u;
constexpr std::int32_t kStateBoltCrank = 55;
// How far the crank's stick goes round each tick while A or D is held: faster than the bolt's
// own limit, so the bolt turns at full speed.
constexpr float kCrankStep = 0.15f;

// ---- The follow camera, turned by the mouse itself ----
//
// Deadlocked's camera behind Ratchet turns by the right stick as a rate that ramps up: the stick
// sets a target turn (0.0524 rad a tick at 0.75 of its travel, 0.1047 at full) and the camera's
// turn grows toward it over about 30 ticks (half a second; 0.0035 rad a tick at full), whatever
// the target, and stops the tick the stick is let go (measured on the box in Sarathos). A mouse made into that stick turned the view by a share of its motion that changed
// thirty-fold with the speed of the motion: 120 px slowly turned about 17 degrees, 600 px in a
// 5-tick flick about 5. So the mouse turns the camera's own angles itself, in proportion to its
// motion, that same tick, with no ramp, smoothing or top speed, and leaves the stick at rest.
//
// The camera's state lies 0x13A730 bytes past the view rows the port's profile reads (level 0's
// 0x22C9E0, relocated to the level loaded; the player's block, whose health is 0x13BAA0 past his
// place the same way): in Sarathos rows 0x22CCE0 and yaw 0x367410, in Boot Camp 0x2301E0 and
// 0x36A910. Seen there (all floats, radians):
constexpr std::uint32_t kL00CameraRows = 0x0022C9E0u;  // the view's rows: forward, left, up
constexpr std::uint32_t kFollowFromRows = 0x13A730u;
constexpr std::uint32_t kFollowCameraSearch = 0x1000u;  // bytes searched each way when it is not there
constexpr std::uint32_t kFollowYaw = 0x00u;        // the heading about z, -pi..pi
constexpr std::uint32_t kFollowFastTurn = 0x08u;   // the full stick's turn a tick (0.1047)
constexpr std::uint32_t kFollowTurn = 0x0Cu;       // the stick's turn a tick at 0.75 (0.0524)
constexpr std::uint32_t kFollowTurnRamp = 0x10u;   // the turn's growth a tick (0.0035)
constexpr std::uint32_t kFollowPitch = 0x20u;      // > 0 looks down
// How much the game turns the camera to a place itself, with the moby at +0x4C and its place at
// +0x50: Boot Camp's "look at" steps hold it at 1, and there the game pulls the yaw back whatever
// the stick does, so the mouse leaves it alone too. In a fight the game sets it below 1 toward the
// enemy near the player's aim (Labyrinth of Death: 0.002 to 0.45, changing every few ticks; the
// view's heading stays the camera's yaw), the stick still turning the camera; so does the mouse.
constexpr std::uint32_t kFollowLookAtWeight = 0x70u;
constexpr float kFollowLookAtFull = 0.999f;
constexpr std::uint32_t kFollowPitchDown = 0x74u;  // its limit looking down (1.4835, 85 degrees)
constexpr std::uint32_t kFollowPitchUp = 0x78u;    // its limit looking up (-1.2217, -70 degrees)
constexpr std::uint32_t kRamBytes = 32u << 20;
// Radians a pixel of mouse motion turns the follow camera at sensitivity 1: the shared direct look's
// (kbm::DirectLook, 0.0015) times this, 0.002, which is the turn the stick-made mouse gave a steady
// 600 pixels a second (the speed it was most even at), so the sensitivity the player chose feels
// about the same, only even.
constexpr float kFollowMouseScale = 1.35f;
// How far the view's heading may be from the camera's yaw (beyond the last tick's own turn) for
// the view to be this camera's: a cutscene's, a vehicle's or another camera's view is not.
constexpr float kFollowViewSlack = 0.05f;
constexpr float kPi = 3.14159265f;

// The player's state word in each level's player block (5dcebb57d; levels 6 and 11 found from
// the moby Ratchet rides, below): 0 where it is not known.
constexpr std::uint32_t player_state_address(int level) {
    switch (level) {
        case 1: return 0x2304D0u;
        case 2: return 0x22D050u;
        case 4: return 0x22CFD0u;
        case 5: return 0x22D410u;
        case 6: return 0x22CED0u;
        case 10: return 0x22D210u;
        case 11: return 0x22CF90u;
        default: return 0u;
    }
}
// While Ratchet drives (49) or mans a turret (152) the right stick steers or aims.
constexpr std::int32_t kStateVehicle = 49;
constexpr std::int32_t kStateTurret = 152;

// ---- Vehicles and turrets, turned by the mouse itself ----
//
// While Ratchet drives or mans a turret, the player block's word 0xC before the state word is the
// moby he rides (its class at +0xBC, its variables block at +0xAC). The right stick turns one of
// two things there, and the mouse turns that same thing itself, by the follow camera's angle a
// pixel, that tick, with no ramp or top speed; the game's own code goes on from there (the
// vehicle's camera follows it, and a vehicle steered by it steers by it).
constexpr std::uint32_t kRiddenFromState = 0x0Cu;  // before the state word
constexpr std::uint32_t kMobyClass = 0xBCu;        // int16
constexpr std::uint32_t kMobyVars = 0xACu;         // its variables block
constexpr std::uint32_t kMobyYaw = 0xF8u;          // the moby's rotation about z
// Where the player blocks of the levels lie (their state words 0x22CED0..0x2304D0 above).
constexpr std::uint32_t kStateScanFrom = 0x0022C000u;
constexpr std::uint32_t kStateScanTo = 0x00231000u;

// 1. Vehicles steered by the stick: the moby's own heading (moby +0xF8), which the vehicle's
// camera chases.
//   - The hovership (Kronos, Night Flight; func_L05_00466298): each tick its turn rate (vars
//     +0x2B8) is damped, the stick's x adds -x * 0.0020 to it (at most 0.1745), and the rate is
//     added to the heading. The stick's y turns its pitch (moby +0xF4, kept in vars +0x174 too)
//     at up to 0.012 a tick, within 0.6981 (40 degrees) up or down, and the pitch stays where it
//     is left (measured), so the mouse turns that itself as well (owner: "up/down still slow").
//   - The hoverbike (Catacrom, Hoverbike Madness): the stick's x turns the heading at a set
//     0.0267 a tick (measured); a heading written there stays, and the camera swings after it.
//     Its stick's y moves neither the bike nor its camera.
struct HeadingKind {
    std::int16_t cls;
    const char* name;
    float pitch_limit;           // 0: the stick's y is not a pitch
    std::uint32_t pitch_copy;  // the pitch's copy in the variables block (0 for none)
};
constexpr std::array<HeadingKind, 2> kHeadingKinds = {{
    {8366, "the hovership", 0.6981f, 0x174u},
    {8276, "the hoverbike", 0.0f, 0u},
}};
constexpr std::uint32_t kMobyPitch = 0xF4u;  // the moby's rotation about y, before its heading

// 2. Vehicles and turrets with a camera of the follow camera's own kind in their variables block
// (func_L00_005C2100 turns it by the stick, as it does the follow camera): the Landstalker (Shaar,
// Stygia; class 8248, its yaw at vars +0x1C0) and Torval's mounted turret (class 9790, vars
// +0x2C0). Any ridden moby's block is searched for one (the kFollow* layout, its numbers as the
// follow camera's checks want them), so a turret or vehicle not seen here is turned the same way.
constexpr std::uint32_t kRiddenCameraSearch = 0x600u;  // bytes of the variables block searched

openrac::Mod* s_mod = nullptr;
float s_follow_last_turn = 0.0f;  // the yaw the mouse turned the follow camera by last tick
std::uint32_t s_ridden_moby = 0;     // the ridden moby whose camera was searched for
std::uint32_t s_ridden_camera = 0;   // its camera (its yaw), 0 for none
kbm::Settings s_set;
kbm::Virtual s_pad;
kbm::KeyStick s_keys;
kbm::MouseLook s_look;
kbm::RingPointer s_ring;
kbm::Latch s_latch;
kbm::Pulser s_pulses;
kbm::MenuDirections s_dirs;
std::array<kbm::Repeat, 4> s_wasd_dirs{};
bool s_ring_open = false;
float s_crank_angle = 0.0f;
std::uint32_t s_tick = kNoTick;
kbm::Capture s_capture;

// Deadlocked's D-pad in play (openrac-mod.json, section "D-pad"; rac4 only). The bots' commands are
// the pad's D-pad (Left: EMP blast, Down: regroup or revive, Right: hack, Up: a further command),
// and the keyboard mod takes the keyboard from the port's own keys, so without keys of their own
// those commands cannot be given. The arrows are free in play (in menus they are the
// menu_* actions, which only count out of play), so they are the defaults.
struct PadKey {
    const char* key;       // the setting's key in openrac-mod.json
    const char* fallback;  // its default, as the manifest's
    std::uint16_t button;  // the pad button it presses
};

constexpr std::array<PadKey, 4> kPadKeys = {{
    {"dpad_up", "ArrowUp,KeyT", kbm::kUp},
    {"dpad_down", "ArrowDown,KeyG", kbm::kDown},
    {"dpad_left", "ArrowLeft,KeyZ", kbm::kLeft},
    {"dpad_right", "ArrowRight,KeyX", kbm::kRight},
}};

// Pad key i's bit in the tick's held set, after the actions' own bits: the latch (a key held as the
// game changes screen waits to be let go) then holds them back as it does an action's.
constexpr kbm::ActionSet pad_bit(std::size_t i) {
    return kbm::ActionSet{1} << (kbm::kActionCount + static_cast<int>(i));
}
static_assert(kbm::kActionCount + static_cast<int>(kPadKeys.size()) <= 64);

std::array<kbm::Binds, kPadKeys.size()> s_pad_binds{};

// Deadlocked defaults layered on top of the shared manifest defaults when the user has not
// rebound QuickSelect: Q (and Right click) are Triangle - Quick Select and the game's "use"
// (teleporters) - and Q no longer resets the camera; Aim (L1) stays unbound, since L1 was the
// owner's jump on Right click. Left Shift walks when Strafe is not separately bound.
void apply_rac4_defaults(kbm::Settings& s) {
    auto& binds = s.binds.binds;
    const auto idx = [](Action a) { return static_cast<std::size_t>(a); };
    // The bind table's names (openrac/keys.h): "KeyQ", not "Q" (which reads as no key).
    static const int kKeyQ = openrac_bind_from_name("KeyQ");
    static const int kShiftLeft = openrac_bind_from_name("ShiftLeft");
    static const int kAltLeft = openrac_bind_from_name("AltLeft");

    if (binds[idx(Action::QuickSelect)][0] == OPENRAC_BIND_MOUSE_RIGHT
        && binds[idx(Action::QuickSelect)][1] == 0) {
        binds[idx(Action::QuickSelect)] = {kKeyQ, OPENRAC_BIND_MOUSE_RIGHT};
        if (binds[idx(Action::CameraReset)][0] == kKeyQ) {
            binds[idx(Action::CameraReset)] = {0, 0};
        }
    }
    if (binds[idx(Action::Strafe)][0] == kShiftLeft
        && binds[idx(Action::Walk)][0] == kAltLeft) {
        binds[idx(Action::Walk)] = {kShiftLeft, 0};   // not Alt: easy to hit by accident and a Windows shortcut key
        binds[idx(Action::Strafe)] = {0, 0};
    }
}

// The D-pad keys' binds from their settings, warning of one that is also bound to an action of play
// (it would press both).
void read_pad_binds(openrac::Mod& mod) {
    for (std::size_t i = 0; i < kPadKeys.size(); ++i) {
        kbm::Binds& binds = s_pad_binds[i];
        // A text that is not a valid bind list falls back to the key's default.
        if (!kbm::parse_binds(kbm::text_setting(mod, kPadKeys[i].key), binds)) {
            kbm::parse_binds(kPadKeys[i].fallback, binds);
        }
        for (int bind : binds) {
            for (int a = 0; bind != 0 && a < kbm::kActionCount; ++a) {
                const auto& action = s_set.binds.binds[static_cast<std::size_t>(a)];
                if (kbm::kActions[static_cast<std::size_t>(a)].group == kbm::Group::Play
                    && (action[0] == bind || action[1] == bind)) {
                    mod.warn(
                        std::string(openrac_bind_to_name(bind)) + " is bound to both "
                        + kPadKeys[i].key + " and " + kbm::kActions[static_cast<std::size_t>(a)].key
                        + ": it does both"
                    );
                }
            }
        }
    }
}

void read_settings(openrac::Mod& mod) {
    s_set = kbm::read_settings(mod, kTicksPerSecond);
    apply_rac4_defaults(s_set);
    read_pad_binds(mod);
    mod.info(std::string("direct mouse camera ") + (s_set.direct_look ? "on" : "off"));
}

// Whether one of a D-pad key's binds is held, or went down since the last tick. The same rule as
// a play action's (kbm::bind_counts): the keyboard's always, the mouse's only in play with the
// cursor captured, nothing while the port's overlay has the input.
bool pad_key_active(const kbm::Binds& binds, const kbm::TickInput& t) {
    if (t.in->overlay != 0) {
        return false;
    }
    for (int bind : binds) {
        if (bind != 0 && (!kbm::is_mouse(bind) || t.play)
            && (openrac_bind_held(t.in, bind) || openrac_bind_pressed(t.in, bind))) {
            return true;
        }
    }
    return false;
}

// Deadlocked's frontend (00_multiplayer_menu.elf) reports overlay <= 0 across title/menus;
// treat <= 0 as Menu so Space/Enter confirm (Cross), Esc/Backspace go back (Triangle),
// and arrows/WASD drive the d-pad. Level > 0 is gameplay.
Context where_is_game() {
    return openrac_guest_overlay() <= 0 ? Context::Menu : Context::Play;
}

// Whether any bind in `b` is held or pressed this tick (used for E = Circle interact in Play).
bool any_key_active(const kbm::Binds& b, const openrac_input* in) {
    if (in->overlay != 0) {
        return false;
    }
    for (int code : b) {
        if (code != 0 && !kbm::is_mouse(code)
            && (openrac_bind_held(in, code) || openrac_bind_pressed(in, code))) {
            return true;
        }
    }
    return false;
}

// Deadlocked Lock-Strafe button mapping in Play; delegates out-of-play contexts to kbm::buttons_for.
std::uint16_t rac4_buttons_for(Context where, kbm::ActionSet held, const openrac_input* in) {
    if (where != Context::Play) {
        std::uint16_t menu = kbm::buttons_for(where, held, /*dialog_kind=*/1);
        // Deadlocked's front end never reads as Title or Movie here, so nothing else would press
        // Start there: Enter (and Space) also press it, for "Press Start" and to skip a movie.
        if ((held & (kbm::bit(Action::MenuConfirm) | kbm::bit(Action::Jump))) != 0) {
            menu = static_cast<std::uint16_t>(menu | kbm::kStart);
        }
        return menu;
    }

    const auto on = [&](Action a) { return (held & kbm::bit(a)) != 0; };
    std::uint16_t b = 0;
    const auto set = [&](bool when, std::uint16_t button) {
        if (when) {
            b = static_cast<std::uint16_t>(b | button);
        }
    };

    set(on(Action::Jump), kbm::kCross);
    // Triangle while Quick Select is held: the game's Quick Select, and "use" on a teleporter pad.
    set(on(Action::QuickSelect), kbm::kTriangle);
    set(on(Action::Fire), kbm::kR1);      // Lock-Strafe primary fire
    set(on(Action::Aim), kbm::kL1);       // Lock-Strafe aim / ADS
    set(on(Action::Wrench), kbm::kSquare);
    set(on(Action::Crouch) || on(Action::Strafe), kbm::kL2);
    set(on(Action::R2), kbm::kR2);
    set(any_key_active(s_set.binds.of(Action::MenuCircle), in), kbm::kCircle);  // E = interact
    set(on(Action::Map), kbm::kSelect);
    set(on(Action::Pause), kbm::kStart);
    // The D-pad: the bots' commands.
    for (std::size_t i = 0; i < kPadKeys.size(); ++i) {
        set((held & pad_bit(i)) != 0, kPadKeys[i].button);
    }
    return b;
}

float wrap_pi(float a) {
    while (a > kPi) {
        a -= 2.0f * kPi;
    }
    while (a < -kPi) {
        a += 2.0f * kPi;
    }
    return a;
}

const char* follow_turn_why(float dx, float dy, std::uint32_t state_at, std::int32_t state);
const char* ridden_turn_why(
    float dx, float dy, std::uint32_t state_at, std::int32_t state, int& taken, std::string& what
);

// The player's state word's place in the loaded level: the known one, else found while Ratchet
// rides something (a word 49 or 152 in the player blocks' range with a moby whose variables block
// is in RAM 0xC before it), kept for the level once found. 0 for none yet.
std::uint32_t state_address(int level) {
    static int s_level = -1;
    static std::uint32_t s_found = 0;
    static std::uint32_t s_next_scan = 0;
    const std::uint32_t known = player_state_address(level);
    if (known != 0 || level <= 1) {
        return known;
    }
    if (level != s_level) {
        s_level = level;
        s_found = 0;
        s_next_scan = 0;
    }
    if (s_found != 0 || s_next_scan-- != 0) {
        return s_found;
    }
    s_next_scan = 30;
    const openrac::Memory m = s_mod->memory();
    for (std::uint32_t at = kStateScanFrom; at < kStateScanTo; at += 4u) {
        const std::int32_t state = m.read<std::int32_t>(at);
        if (state != kStateVehicle && state != kStateTurret) {
            continue;
        }
        const std::uint32_t moby = m.read<std::uint32_t>(at - kRiddenFromState);
        if (moby < 0x01000000u || moby + 0x100u > kRamBytes || (moby & 0xFu) != 0) {
            continue;
        }
        const std::uint32_t vars = m.read<std::uint32_t>(moby + kMobyVars);
        if (vars >= 0x00100000u && vars < kRamBytes && m.read<std::int16_t>(moby + kMobyClass) > 0) {
            s_found = at;
            s_mod->info("the player's state word of level " + std::to_string(level) + " found");
            break;
        }
    }
    return s_found;
}

// The camera (or vehicle, or turret) turned by (dx, dy) pixels of motion (the mouse's at
// kFollowMouseScale, the gyro's already in DirectLook's pixels) itself, where the mouse can:
// which axes it took (1 the turn, 2 the tilt; 3 both, even for no motion), the rest left to the
// right stick. The log says which it is whenever that changes, and why the stick.
int direct_turn(float dx, float dy) {
    static std::string s_said;
    const int level = openrac_guest_overlay();
    const std::uint32_t state_at = state_address(level);
    const std::int32_t state =
        state_at != 0 ? s_mod->memory().read<std::int32_t>(state_at) : std::int32_t{-1};
    int taken = 0;
    std::string now;
    if (state == kStateVehicle || state == kStateTurret) {
        std::string what;
        const char* why = ridden_turn_why(dx, dy, state_at, state, taken, what);
        now = why == nullptr ? what + (taken == 3 ? " itself" : " itself, its tilt the right stick")
                             : std::string("the right stick (") + why + ")";
        s_follow_last_turn = 0.0f;
    } else {
        const char* why = follow_turn_why(dx, dy, state_at, state);
        taken = why == nullptr ? 3 : 0;
        now = why == nullptr ? std::string("the follow camera itself")
                             : std::string("the right stick (") + why + ")";
    }
    if (now != s_said) {
        s_said = now;
        s_mod->info("the mouse turns " + now);
    }
    return taken;
}

// Whether `cam` holds a camera of the follow camera's kind (kFollow* offsets from its yaw).
bool camera_at(const openrac::Memory& m, std::uint32_t cam) {
    const float yaw = m.read<float>(cam + kFollowYaw);
    const float fast = m.read<float>(cam + kFollowFastTurn);
    const float turn = m.read<float>(cam + kFollowTurn);
    const float ramp = m.read<float>(cam + kFollowTurnRamp);
    const float pitch = m.read<float>(cam + kFollowPitch);
    const float down = m.read<float>(cam + kFollowPitchDown);
    const float up = m.read<float>(cam + kFollowPitchUp);
    return std::isfinite(yaw) && std::fabs(yaw) <= kPi + 0.01f && turn > 0.0001f && fast >= turn
           && fast < 1.0f && ramp > 0.00001f && ramp < 0.1f && up < -0.001f && up > -1.6f
           && down > 0.001f && down < 1.6f && std::isfinite(pitch) && pitch >= up - 0.01f
           && pitch <= down + 0.01f;
}

// Turns the camera at `cam` by (d_yaw, d_pitch), its tilt within its limits.
void turn_camera(const openrac::Memory& m, std::uint32_t cam, float d_yaw, float d_pitch) {
    const float yaw = m.read<float>(cam + kFollowYaw);
    const float pitch = m.read<float>(cam + kFollowPitch);
    const float down = m.read<float>(cam + kFollowPitchDown);
    const float up = m.read<float>(cam + kFollowPitchUp);
    if (d_yaw != 0.0f) {
        m.write<float>(cam + kFollowYaw, wrap_pi(yaw + d_yaw));
    }
    if (d_pitch != 0.0f) {
        m.write<float>(cam + kFollowPitch, std::clamp(pitch + d_pitch, up, down));
    }
}

// Null when the ridden vehicle or turret was turned (`taken` its axes, `what` its name); else why
// not.
const char* ridden_turn_why(
    float dx, float dy, std::uint32_t state_at, std::int32_t state, int& taken, std::string& what
) {
    openrac::Memory m = s_mod->memory();
    const std::uint32_t moby = m.read<std::uint32_t>(state_at - kRiddenFromState);
    if (moby < 0x00100000u || moby + 0x100u > kRamBytes || (moby & 0xFu) != 0) {
        return "a vehicle or turret not known";
    }
    // DirectLook's senses: mouse right turns right (the angle falls, as the stick's right turns
    // it), mouse down looks down (pitch rises), unless Invert is on.
    const float d_yaw = kbm::DirectLook::yaw(dx, dy, s_set.look);
    const float d_pitch = kbm::DirectLook::pitch(dx, dy, s_set.look);
    const std::int16_t cls = m.read<std::int16_t>(moby + kMobyClass);
    for (const HeadingKind& k : kHeadingKinds) {
        if (k.cls != cls) {
            continue;
        }
        const float yaw = m.read<float>(moby + kMobyYaw);
        if (!std::isfinite(yaw) || std::fabs(yaw) > kPi + 0.01f) {
            return "a vehicle not set up";
        }
        if (d_yaw != 0.0f) {
            m.write<float>(moby + kMobyYaw, wrap_pi(yaw + d_yaw));
        }
        what = k.name;
        taken = 1;
        if (k.pitch_limit == 0.0f) {
            return nullptr;
        }
        // The pitch the same way, the mouse's down as the stick's down (the pitch rises).
        const float pitch = m.read<float>(moby + kMobyPitch);
        const std::uint32_t vars = m.read<std::uint32_t>(moby + kMobyVars);
        if (!std::isfinite(pitch) || std::fabs(pitch) > k.pitch_limit + 0.01f || vars < 0x00100000u
            || vars + k.pitch_copy + 4u > kRamBytes) {
            return nullptr;
        }
        if (d_pitch != 0.0f) {
            const float next = std::clamp(pitch + d_pitch, -k.pitch_limit, k.pitch_limit);
            m.write<float>(moby + kMobyPitch, next);
            m.write<float>(vars + k.pitch_copy, next);
        }
        taken = 3;
        return nullptr;
    }
    // A camera of its own: searched for once for each moby ridden (and again if it stops being
    // one).
    if (moby != s_ridden_moby || (s_ridden_camera != 0 && !camera_at(m, s_ridden_camera))) {
        s_ridden_moby = moby;
        s_ridden_camera = 0;
        const std::uint32_t vars = m.read<std::uint32_t>(moby + kMobyVars);
        if (vars >= 0x00100000u && vars + kRiddenCameraSearch + 0x80u <= kRamBytes) {
            for (std::uint32_t at = vars; at < vars + kRiddenCameraSearch; at += 4u) {
                if (camera_at(m, at)) {
                    s_ridden_camera = at;
                    break;
                }
            }
        }
    }
    if (s_ridden_camera == 0) {
        return state == kStateTurret ? "a turret not known" : "a vehicle not known";
    }
    if (m.read<float>(s_ridden_camera + kFollowLookAtWeight) >= kFollowLookAtFull) {
        return "the game aims the camera";
    }
    turn_camera(m, s_ridden_camera, d_yaw, d_pitch);
    what = state == kStateTurret ? "the turret's camera" : "the vehicle's camera";
    taken = 3;
    return nullptr;
}

// The follow camera of the loaded level: kFollowFromRows past the relocated level-0 rows in most
// levels, but not all (DreadZone Control Level's lies 0x40 further on, so the mouse fell back to
// the right stick there, and the game's aim assist slowed that stick near enemies). When it is not
// there the bytes around are searched for one, every 30 ticks until found, and the place is kept
// for the level. 0 for none.
std::uint32_t follow_camera(const openrac::Memory& m, int level, std::uint32_t rows) {
    static int s_level = -1;
    static std::uint32_t s_found = 0;
    static std::uint32_t s_next_scan = 0;
    const std::uint32_t expected = rows + kFollowFromRows;
    if (level != s_level) {
        s_level = level;
        s_found = 0;
        s_next_scan = 0;
    }
    if (camera_at(m, expected)) {
        return expected;
    }
    if (s_found != 0 && camera_at(m, s_found)) {
        return s_found;
    }
    if (s_next_scan-- != 0) {
        return 0;
    }
    s_next_scan = 30;
    // Nearest first, so a camera a little off the expected place wins over a farther one.
    for (std::uint32_t off = 4u; off <= kFollowCameraSearch; off += 4u) {
        for (const std::uint32_t at : {expected + off, expected - off}) {
            if (camera_at(m, at)) {
                s_found = at;
                s_mod->info(
                    "the follow camera of level " + std::to_string(level) + " found "
                    + std::to_string(static_cast<std::int32_t>(at - expected))
                    + " bytes from its usual place"
                );
                return s_found;
            }
        }
    }
    return 0;
}

// Null when the follow camera was turned (or would be, for no motion); else why not.
const char* follow_turn_why(float dx, float dy, std::uint32_t state_at, std::int32_t state) {
    openrac::Memory m = s_mod->memory();
    const int level = openrac_guest_overlay();
    (void)state_at;
    (void)state;
    const std::uint32_t rows = s_mod->relocate_level(0, kL00CameraRows);
    if (level <= 0 || rows < 0x00100000u
        || rows + kFollowFromRows + kFollowCameraSearch + 0x80u > kRamBytes) {
        return "no level";
    }
    const std::uint32_t cam = follow_camera(m, level, rows);
    if (cam == 0) {
        return "no follow camera";
    }
    const float yaw = m.read<float>(cam + kFollowYaw);
    const float fast = m.read<float>(cam + kFollowFastTurn);
    const float turn = m.read<float>(cam + kFollowTurn);
    const float ramp = m.read<float>(cam + kFollowTurnRamp);
    const float pitch = m.read<float>(cam + kFollowPitch);
    const float down = m.read<float>(cam + kFollowPitchDown);
    const float up = m.read<float>(cam + kFollowPitchUp);
    // The camera's own numbers, as seen: anything else is not this camera (or not yet set up).
    const bool sane = std::isfinite(yaw) && std::fabs(yaw) <= kPi + 0.01f && turn > 0.0f
                      && fast >= turn && fast < 1.0f && ramp > 0.0f && ramp < 0.1f
                      && up < 0.0f && up > -1.6f && down > 0.0f && down < 1.6f
                      && std::isfinite(pitch) && pitch >= up - 0.01f && pitch <= down + 0.01f;
    if (!sane) {
        return "no follow camera";
    }
    // A look-at the game holds in full (Boot Camp's steps: 1) takes the camera from the player; a
    // partial one (the pull toward an enemy in a fight, at most about 0.45, which the stick turns
    // through) leaves it to the mouse, as it does to the stick.
    if (m.read<float>(cam + kFollowLookAtWeight) >= kFollowLookAtFull) {
        return "the game aims the camera";
    }
    // The view on screen is this camera's: its heading is the camera's yaw (give or take the last
    // tick's turn, the game's or the mouse's).
    const float fx = m.read<float>(rows);
    const float fy = m.read<float>(rows + 4u);
    if (!(fx * fx + fy * fy > 0.0025f)
        || std::fabs(wrap_pi(std::atan2(fy, fx) - yaw))
               > kFollowViewSlack + fast + std::fabs(s_follow_last_turn)) {
        return "another camera has the view";
    }
    s_follow_last_turn = 0.0f;
    if (dx == 0.0f && dy == 0.0f) {
        return nullptr;
    }
    // DirectLook's senses: mouse right turns right (yaw falls, as the stick's right does), mouse
    // down looks down (pitch rises), unless Invert is on.
    const float d_yaw = kbm::DirectLook::yaw(dx, dy, s_set.look);
    const float d_pitch = kbm::DirectLook::pitch(dx, dy, s_set.look);
    m.write<float>(cam + kFollowYaw, wrap_pi(yaw + d_yaw));
    m.write<float>(cam + kFollowPitch, std::clamp(pitch + d_pitch, up, down));
    s_follow_last_turn = d_yaw;
    return nullptr;
}

void step(const openrac_input* in, const kbm::PadState& pad) {
    const Context where = where_is_game();
    static const bool kScriptedHidden = [] {
        const char* h = std::getenv("OPENRAC_HIDDEN");
        const char* k = std::getenv("OPENRAC_KEYS");
        return h != nullptr && h[0] != '\0' && k != nullptr && k[0] != '\0';
    }();
    s_capture.update(*s_mod, s_set.capture, where == Context::Play && !kScriptedHidden, in);

    kbm::TickInput t;
    t.in = in;
    t.where = where;
    kbm::where_mouse_counts(t);
    if (kScriptedHidden && where == Context::Play && in->overlay == 0) {
        t.play = true;
    }

    kbm::ActionSet raw_held = kbm::actions_held(s_set.binds, t);
    for (std::size_t i = 0; i < kPadKeys.size(); ++i) {
        if (pad_key_active(s_pad_binds[i], t)) {
            raw_held |= pad_bit(i);
        }
    }
    const kbm::ActionSet held = s_latch.filter(where, raw_held);

    s_pad = kbm::Virtual{};
    s_pad.held = rac4_buttons_for(where, held, in);

    if (where != Context::Play) {
        s_ring_open = false;
        s_ring.reset();
        s_look.reset();
        s_dirs.step(s_set.binds, t, held, /*wheel_steps=*/true, s_pulses, s_pad);
        constexpr std::array<Action, 4> kMoveDirs = {
            Action::MoveForward, Action::MoveBack, Action::MoveLeft, Action::MoveRight
        };
        constexpr std::array<std::uint16_t, 4> kPadDirs = {
            kbm::kUp, kbm::kDown, kbm::kLeft, kbm::kRight
        };
        for (std::size_t i = 0; i < kMoveDirs.size(); ++i) {
            if (s_wasd_dirs[i].step((held & kbm::bit(kMoveDirs[i])) != 0)) {
                s_pad.held = static_cast<std::uint16_t>(s_pad.held | kPadDirs[i]);
            }
        }
        kbm::left_stick(t, held, /*ring=*/false, s_set, s_ring, s_keys, s_pad);
        return;
    }

    s_dirs.reset();
    s_wasd_dirs = {};
    s_pulses.clear();

    const bool ring = (held & kbm::bit(Action::QuickSelect)) != 0;
    if (ring && !s_ring_open) {
        s_ring.reset();
    }
    s_ring_open = ring;

    kbm::left_stick(t, held, ring, s_set, s_ring, s_keys, s_pad);

    // The bolt crank wants the left stick turned in circles, which keys cannot do: while Ratchet
    // holds a bolt, A turns a full-tilt stick round one way and D the other.
    const bool left = (held & kbm::bit(Action::MoveLeft)) != 0;
    const bool right = (held & kbm::bit(Action::MoveRight)) != 0;
    if (left != right && s_mod->memory().read<std::int32_t>(kPlayerState) == kStateBoltCrank) {
        s_crank_angle += left ? kCrankStep : -kCrankStep;
        s_pad.left_x = std::cos(s_crank_angle);
        s_pad.left_y = std::sin(s_crank_angle);
    }

    const bool aiming = (held & kbm::bit(Action::Aim)) != 0;
    const kbm::GyroLook gyro = kbm::gyro_look(t, s_set, aiming);

    if (!ring && (t.play || gyro.on) && !pad.look) {
        // Deadlocked's positive pad right-stick X turns the camera right, so mouse X keeps that
        // same sign. Gyro yaw already follows the pad convention.
        const float mouse_dx = t.play ? in->mouse_dx : 0.0f;
        const float mouse_dy = t.play ? in->mouse_dy : 0.0f;
        // The camera behind Ratchet, or a known vehicle's or turret's heading: the mouse turns it
        // itself (direct_turn), the stick at rest on the axes it took.
        const int taken =
            s_set.direct_look
                ? direct_turn(
                      mouse_dx * kFollowMouseScale + gyro.dx, mouse_dy * kFollowMouseScale + gyro.dy
                  )
                : 0;
        if (taken == 3) {
            s_look.reset();
        } else {
            const float dx = (taken & 1) != 0 ? 0.0f : mouse_dx + gyro.dx;
            const float dy = (taken & 2) != 0 ? 0.0f : mouse_dy + gyro.dy;
            // Any other camera (a vehicle's, a turret's): the right stick, a rate. A three-tick
            // filter softens sparse mouse events on both axes while returning smoothly to centre
            // and never fighting a pad.
            s_look.step_rate(dx, dy, s_set.look);
            s_pad.right_x = s_look.x;
            s_pad.right_y = s_look.y;
        }
    } else {
        s_look.reset();
        s_follow_last_turn = 0.0f;
    }
}

void on_pad(int port, std::uint8_t* report, int size) {
    // A controller's right stick pushed out of its rest always wins over the mouse: whatever the
    // tick's first read said (kbm::PadState::look), this read's own report decides, so the mouse
    // never writes over a stick the player is holding.
    const bool pad_look = port == 0 && size >= kbm::kMinReportSize
                          && (std::abs(report[2] - kbm::kStickRestByte) > kbm::kPadLookDeadBytes
                              || std::abs(report[3] - kbm::kStickRestByte) > kbm::kPadLookDeadBytes);
    const std::uint8_t right_x = size > 2 ? report[2] : kbm::kStickRestByte;
    const std::uint8_t right_y = size > 3 ? report[3] : kbm::kStickRestByte;
    kbm::on_pad(*s_mod, port, report, size, s_tick, s_pad, step);
    if (pad_look) {
        report[2] = right_x;
        report[3] = right_y;
    }
}

void load(openrac::Mod& mod) {
    if (mod.game() != "rac4") {
        throw openrac::Error("this is Deadlocked's keyboard and mouse");
    }
    if (!mod.has_input()) {
        throw openrac::Error("needs OpenRAC with mod interface 1.3 (the keyboard and mouse)");
    }
    s_mod = &mod;
    read_settings(mod);
    s_pad = kbm::Virtual{};
    s_keys = kbm::KeyStick{};
    s_look.reset();
    s_ring.reset();
    s_latch = kbm::Latch{};
    s_pulses.clear();
    s_dirs.reset();
    s_wasd_dirs = {};
    s_ring_open = false;
    s_crank_angle = 0.0f;
    s_tick = kNoTick;
    s_capture.reset();

    mod.take_input(OPENRAC_INPUT_KEYBOARD | OPENRAC_INPUT_MOUSE);
    mod.on_settings([] { read_settings(*s_mod); });
    mod.on_pad([](int port, std::uint8_t* report, int size) { on_pad(port, report, size); });
    mod.info("keyboard and mouse on Ratchet: Deadlocked (" + std::string(mod.version()) + ")");
}

}  // namespace

namespace openrac::keyboard_mouse {

void query(openrac_mod_info* info) {
    info->api_major = OPENRAC_MOD_API_MAJOR;
    info->api_minor = OPENRAC_MOD_API_MINOR;
    info->id = "keyboard-mouse";
    info->version = "2.3.0";
}

int load(const openrac_api* api, openrac_mod* mod) {
    return openrac::detail::load_built_in(api, mod, "keyboard-mouse", ::load);
}

}  // namespace openrac::keyboard_mouse
