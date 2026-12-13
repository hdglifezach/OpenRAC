/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (c) 2026 the OpenRAC contributors
 *
 * The test menu (frontend/test_menu.h): what a game gives it. A game that fills one (its host code,
 * when OPENRAC_TEST_MENU=1) gets the menu; the menu itself is the window's (frontend/test_menu.cpp).
 * Every call is made on the game's thread, between two of its ticks. */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef struct openrac_test_menu_game {
    int places; /* the planets and arenas, in story order */
    const char* (*place_name)(int place);
    /* Its challenges (0 when none can be started from the menu yet) and their retail names. */
    int (*challenges)(int place);
    const char* (*challenge_name)(int place, int challenge);
    /* "campaign", "finale", "dread" or "" */
    const char* (*challenge_kind)(int place, int challenge);
    /* A short line shown beside a place the menu cannot start (NULL when it can). */
    const char* (*place_note)(int place);
    /* Starts the challenge: 1 when the game was sent there, 0 when it cannot be now, 2 when the game
     * must start again to do it (the menu does that, with OPENRAC_TEST_MENU_START), 3 when the game
     * was sent to the planet with the challenge to be picked from its pause menu's CHALLENGES page. */
    int (*start)(int place, int challenge);
    /* In a game started again by the menu after loading the card's slot (OPENRAC_TEST_MENU_SLOT): the
     * pick to make when the loaded save asks for its level (1 taken). May be NULL. */
    int (*start_after_load)(int place, int challenge);
    /* 1 while a pick is still on its way (over the front end, or its level not yet in a while): the
     * fast load runs until then. May be NULL. */
    int (*loading)(void);
    /* A pick the level does not start by itself (a planet's dread challenges come up at Planet Select):
     * the row of its planet on Planet Select (from 0, DreadZone Station first) once that screen is up,
     * else -1. The fast load then picks it there as a player does. May be NULL. */
    int (*planet_select_row)(void);
    /* Kill all enemies: every live moby of the level gets lethal damage through the game's own damage
     * path (spread over the next ticks). May be NULL. */
    void (*kill_all)(void);
    /* Once a tick (game thread): the cheats switched on, and any work a start left for later. */
    void (*tick)(int god, int ammo);
} openrac_test_menu_game;

/* Set by the game's host when OPENRAC_TEST_MENU=1; NULL otherwise (game/common/main.cpp). */
extern const openrac_test_menu_game* openrac_game_test_menu;

#ifdef __cplusplus
}
#endif
