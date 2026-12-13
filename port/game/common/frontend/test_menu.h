// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors
//
// The test menu (OPENRAC_TEST_MENU=1, for play-testing; off otherwise): L on the keyboard or
// Select+R1 on a pad opens it over the paused game. Page 1 lists the game's planets and arenas in
// story order, then three switches (God mode, Infinite ammo, Save state F8); page 2 a planet's
// challenges by their retail names. Enter / Cross on a challenge sends the game straight into it.
// Up/Down (D-pad) move, Enter/Right/Cross pick, Esc/Left/Backspace/Circle go back, L closes (the game stays held until the closing key is let go); G, I and
// F8 work the switches from page 1. What it can start is the game's (test_menu_host.h).
//
// Picked inside a level, the game is started again (same command line) with
// OPENRAC_TEST_MENU_START=PLACE:CHALLENGE:GOD:AMMO and does the pick over the front end: a level could
// not be left safely from the menu. The memory card is not touched.
//
// Scripted checks: OPENRAC_TEST_MENU_KEYS="CLOCK:KEY,..." presses KEY (l, up, down, left,
// right, enter, esc, g, i) at the menu's clock CLOCK (ticks plus paused pictures, from the start); a '|' ends this process's keys and hands the
// rest to the process the menu starts;
// OPENRAC_TEST_MENU_NOPAUSE=1 leaves the game running under the open menu (so OPENRAC_SHOT sees it).

#pragma once

#include <cstdint>

#include <SDL3/SDL.h>

namespace openrac::frontend::test_menu {

// True when the game filled the menu's needs (OPENRAC_TEST_MENU=1 and a game that has one).
bool enabled();

// A window event: true if the menu took it (the game does not see it).
bool event(const SDL_Event& event);

// Once a tick, on the game's thread (`frame`: the window's frame counter): runs a start the menu
// asked for, the switches and Kill all enemies (B, the menu's row, OPENRAC_TEST_KILL_ALL).
void update(std::uint64_t frame);

// The menu holds the game (paused while it is open).
bool holding();

// Pad 0 as the game is about to read it (after OPENRAC_PRESS): during the fast load ('.' with
// OPENRAC_TEST_MENU_QUICK) the player's input is replaced by the Load Game presses.
void filter_pad(std::uint16_t& buttons, std::uint8_t analog[4], std::uint64_t frame);

// Once a picture drawn while the game is held.
void held_picture();

// Draws the menu over the finished frame, if open.
void draw(unsigned framebuffer, int width, int height);

void release();

}  // namespace openrac::frontend::test_menu
