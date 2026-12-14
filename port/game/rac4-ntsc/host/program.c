/* SPDX-License-Identifier: GPL-3.0-or-later
 * Which of Deadlocked's programs is loaded, and --level N from the front end.
 *
 * The boot loop (func_00157C58) calls the running program's entry (the front end's 0x00437EB0
 * first), and when it returns func_001579A0 copies the next program in from the block at D_21DA24
 * and returns its entry: a level's program is a whole game of its own (its .text at about
 * 0x003C0000, ~3 MB) loaded over the front end's. The level number it loads is D_0021DE10. The port
 * wraps func_001579A0 to say which overlay a code address means (hostgen.json "overlay_hook").
 *
 * The front end leaves for a level as func_0045CA60 (request_level_change) does: the next level in
 * D_002212E0 and the exit word D_0021EDBC set, which the front end's loop (0x00437EB0) tests. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "openrac/game_host.h"
#include "openrac/guest.h"
#include "openrac/host_env.h"

#define LEVELS 75
#define CURRENT_LEVEL 0x0021DE10u
#define NEXT_LEVEL 0x002212E0u
#define FRONT_END_EXIT 0x0021EDBCu
#define SEEN_PICTURES 0x00221F20u
#define SEEN_PICTURES_BYTES 4
#define CHALLENGES 0x001F87F0u
#define CHALLENGE_BLOCK 0x304u
#define BOT_UPGRADES 0x00171B80u

static int loaded_overlay = OPENRAC_OVERLAY_EXE;

static const char* const level_names[LEVELS] = {
    [0] = "Multiplayer Menu",
    [1] = "DreadZone Station",
    [2] = "Catacrom IV",
    [4] = "Sarathos",
    [5] = "Kronos",
    [6] = "Shaar",
    [7] = "Orxon",
    [8] = "Valix Belt",
    [10] = "Torval",
    [11] = "Stygia",
    [13] = "Maraxus",
    [14] = "Ghost Station",
    [15] = "DreadZone Station Interior",
    [41] = "Battledome",
};

/* The flight between planets also plays inside the planet left's program (game mode 6, the word
 * at 0x0021DDB4, the same in every program): the ship's sequence word (boot data) is 0 while it
 * leaves the planet, drawn in the planet's sky, and 4 for the flight through space, whose world is
 * the loading pack's (level 97: stars, the planet ahead, the ship), as the frontend draws it
 * (world_to_draw). Seen leaving Sarathos for Shaar: 0 at the take-off, 4 under the "Shaar" caption. */
#define GAME_MODE  0x0021DDB4u
#define SHIP_STATE 0x001DFC54u

static openrac_front_end front_end = {
    .levels = LEVELS,
    .level_names = level_names,
    .level = CURRENT_LEVEL,
    .ship_state = SHIP_STATE,
};

/* The game mode a level's program runs in (openrac_game_mode). */
static int level_mode(uint32_t* mode) {
    memcpy(mode, G(GAME_MODE), sizeof *mode);
    return 1;
}

int rac4_loading_active(void);   /* host/render.c */
void rac4_loading_install(void); /* host/render.c */

/* The loading screen's flight to Dreadzone Station is drawn as a world of its own, the loading
 * pack's (GameProfile::loading_world, level 97): world_to_draw's -2 while it shows. */
static int loading_flight(void) {
    return rac4_loading_active() ? 0 : -1;
}

/* The hero, for OPENRAC_WALK, OPENRAC_RECORD and the camera tools (frontend/record.cpp): his place and
 * turn and the player's state, from the player's block. Level 1 (the station and the Battledome) keeps
 * its place at 0x2302E0, its turn (x, y, yaw) at 0x369010 and its state at 0x2304D0; Catacrom IV's block
 * lies 0x3480 lower, Sarathos's (level 4) 0x80 lower still (place 0x22CDE0; its turn reads the yaw the
 * Landstalker holds too: -1.544 on its pad), Kronos's (level 5) 0x30C0 lower (place 0x22D220), the Valix Belt's
 * (level 7) 0x3640 lower (place 0x22CCA0, turn 0x3659D0, state 0x22CE90) and Torval's (level 10) 0x32C0 lower
 * (place 0x22D020, state 0x22D210: 49 on the hoverbike). Measured the same way (RAM dumps at f3500 after a
 * warp: the place equals Ratchet's moby (class 9207) +0x10, copied again at +0x60 and +0x130, health
 * 10/10 at the place + 0x13BAA0): Orxon (level 8) 0x35C0 lower (place 0x22CD20), Stygia (level 11) 0x3540
 * (place 0x22CDA0, turn yaw 2.62), Maraxus (level 13) 0x32C0 (place 0x22D020), Ghost Station (level 14)
 * 0x3400 (place 0x22CEE0). Shaar (level 6) has its place 0x3600 lower (0x22CCE0) but its turn and health
 * only 0x35C0 lower (turn 0x365A50, health 0x3687C0). A level whose block is not known says no hero. */
#define HERO_POSITION 0x002302E0u
#define HERO_ROTATION 0x00369010u
#define HERO_STATE 0x002304D0u
#define CATACROM_BLOCK 0x3480u
#define SARATHOS_BLOCK 0x3500u
#define KRONOS_BLOCK 0x30C0u
#define SHAAR_BLOCK 0x3600u
#define SHAAR_TURN_BLOCK 0x35C0u
#define VALIX_BLOCK 0x3640u
#define ORXON_BLOCK 0x35C0u
#define TORVAL_BLOCK 0x32C0u
#define STYGIA_BLOCK 0x3540u
#define MARAXUS_BLOCK 0x32C0u
#define GHOST_STATION_BLOCK 0x3400u
#define CONTROL_BLOCK 0x3500u /* DreadZone Control (level 15): place 0x22CDE0, as Sarathos (RAM dump f4000: hero moby 0x1CFE1C0) */

static int hero(float position[3], float rotation[3], int32_t* state) {
    int32_t level;
    uint32_t lower = 0;
    memcpy(&level, G(CURRENT_LEVEL), sizeof level);
    if (level == 2) {
        lower = CATACROM_BLOCK;
    } else if (level == 4) {
        lower = SARATHOS_BLOCK;
    } else if (level == 5) {
        lower = KRONOS_BLOCK;
    } else if (level == 6) {
        lower = SHAAR_BLOCK;
    } else if (level == 7) {
        lower = VALIX_BLOCK;
    } else if (level == 8) {
        lower = ORXON_BLOCK;
    } else if (level == 10) {
        lower = TORVAL_BLOCK;
    } else if (level == 11) {
        lower = STYGIA_BLOCK;
    } else if (level == 13) {
        lower = MARAXUS_BLOCK;
    } else if (level == 14) {
        lower = GHOST_STATION_BLOCK;
    } else if (level == 15) {
        lower = CONTROL_BLOCK;
    } else if (level != 1) {
        return 0;
    }
    const uint32_t turn_lower = level == 6 ? SHAAR_TURN_BLOCK : lower;
    memcpy(position, G(HERO_POSITION - lower), 3 * sizeof(float));
    memcpy(rotation, G(HERO_ROTATION - turn_lower), 3 * sizeof(float));
    memcpy(state, G(HERO_STATE - lower), sizeof *state);
    return 1;
}

void rac4_test_menu_install(void);           /* host/test_menu.c: OPENRAC_TEST_MENU=1 */
void rac4_test_menu_front_end_probe(void);    /* host/test_menu.c */
void rac4_test_menu_leaving_front_end(void);  /* host/test_menu.c */
void rac4_test_menu_program_loaded(void);     /* host/test_menu.c */

void rac4_install_front_end(void) {
    openrac_game_front_end = &front_end;
    rac4_test_menu_install();
    openrac_game_flight = loading_flight;
    openrac_game_mode = level_mode;
    openrac_game_hero = hero;
    rac4_loading_install();
}

/* The programs' range (hostgen.json "relocate"): what a level's program replaces, from .lit up to
 * above the longest level's .text (level 0's ends at 0x0077E120). */
#define PROGRAMS_LOW 0x0021E180u
#define PROGRAMS_HIGH 0x00800000u
#define PROGRAM_GP 0x0022597Fu /* $gp, main.elf's .reginfo, the same in every program */

static int32_t word(gaddr at) {
    int32_t v;
    memcpy(&v, G(at), sizeof v);
    return v;
}

static void set_word(gaddr at, int32_t v) {
    memcpy(G(at), &v, sizeof v);
}

/* Orxon's vehicle count is the delay-slot load from $gp - 0x52bb.
 * The matched C reads its own entry instruction at 0x0065FA40 instead. */
int func_L08_0065FA40(void) {
    return word(PROGRAM_GP - 0x52BBu);
}

/* These two delay-slot loads have the same self-addressed global in their matched C. */
long long func_L15_00518658(void) {
    long long value;
    memcpy(&value, G(PROGRAM_GP - 0x7F27u), sizeof value);
    return value;
}

float func_L41_0059F768(void) {
    float value;
    memcpy(&value, G(PROGRAM_GP - 0x26F3u), sizeof value);
    return value;
}

int func_001579A0__game(void);
void func_004E5550(void);
static int code_overlay(void);

int func_001579A0(void) {
    static int range_set;
    if (!range_set) {
        range_set = 1;
        /* As rac3-pal: only $gp and the levels' range. The executable's own C is not relocated
         * (its front end gives way to the levels' copies, which hostgen names apart: hostgen.json
         * "place_kinds_as_levels"). A level function named after another level (func_L00_...) is
         * paired with the loaded level's code from that level's program
         * (<data>/decompiler_out/rac4/levels/NN/overlay.bin, program/levels.cpp). */
        openrac_guest_set_relocation(0, 0, PROGRAM_GP, NULL, 0, 0);
        openrac_guest_set_level_range(PROGRAMS_LOW, PROGRAMS_HIGH);
        openrac_guest_set_overlay_source(code_overlay);
    }
    if (loaded_overlay == OPENRAC_OVERLAY_EXE) {
        rac4_test_menu_leaving_front_end(); /* a test-menu pick waiting for a loaded save */
    }
    const int entry = func_001579A0__game();
    const int level = word(CURRENT_LEVEL);
    loaded_overlay = level >= 0 && level < LEVELS ? level : OPENRAC_OVERLAY_EXE;
    rac4_test_menu_program_loaded(); /* a test-menu pick's challenge index, from the program's start */
    fprintf(
        stderr,
        "[info] rac4: next program: level %d (next word %d), entry 0x%08x\n",
        level,
        word(NEXT_LEVEL),
        (unsigned)entry
    );
    return entry;
}

/* hostgen.json: "overlay_hook": true. */
int openrac_game_loaded_overlay(void) {
    return loaded_overlay;
}

/* The overlay whose functions answer a code address: the level program loaded, as the catalogue
 * knows it. 33 of the disc's levels load a program byte-identical to a lower-numbered level's
 * (config/us/levels.tsv, last column): split screen's 21-35 are levels 1-15's programs (co-op),
 * the multiplayer maps 42-54 and 61-74 are Battledome Tower's (41). The catalogue and the level
 * dumps have only the first of each, so the port's functions for 21 are level 1's. */
static int code_overlay(void) {
    const int level = loaded_overlay;
    if (level >= 21 && level <= 35) {
        return level - 20;
    }
    if (level >= 42 && level <= 74) {
        return 41;
    }
    return level;
}

void openrac_game_restore_overlay(int overlay) {
    loaded_overlay = overlay >= 0 && overlay < LEVELS ? overlay : OPENRAC_OVERLAY_EXE;
}

/* OPENRAC_RAC4_NEXT=FRAME:LEVEL, and --level N with OPENRAC_DIRECT (at the DIRECT_FRAME-th VIF1
 * chain, once the main menu runs): the front end is sent to LEVEL. Called with each VIF1 chain
 * sent (dma.c). */
#define DIRECT_FRAME 1000

void rac4_program_probe(void) {
    rac4_test_menu_front_end_probe();
    static long frame = -1, level;
    static long sent;
    if (frame < 0) {
        const char* v = openrac_env_string("OPENRAC_RAC4_NEXT");
        char* end = NULL;
        frame = v != NULL ? strtol(v, &end, 10) : 0;
        level = end != NULL && *end == ':' ? strtol(end + 1, NULL, 10) : -1;
        if (frame <= 0 && openrac_game_start_level >= 0
            && openrac_env_string("OPENRAC_DIRECT") != NULL) {
            frame = DIRECT_FRAME;
            level = openrac_game_start_level;
        }
    }
    if (frame <= 0 || level < 0 || loaded_overlay != OPENRAC_OVERLAY_EXE || ++sent != frame) {
        return;
    }
    fprintf(
        stderr,
        "[info] rac4: the front end was sent to level %ld (current %d)\n",
        level,
        word(CURRENT_LEVEL)
    );
    if (level == 1) {
        /* Level 1 as the main menu's New Game leaves for it (func_004D3618's first case):
         * func_004E5550 sets 0x00171B2C, 0x001DFC48 and 0x0021DAD8 to 1 and calls
         * request_level_change(1, 1, -1). Writing only the next level skipped those words. */
        func_004E5550();
    } else {
        /* A planet's challenges: 12-byte records in its 0x304-byte progress block at 0x001F87F0,
         * status at +8 (bit 0 exists, bit 1 = available, bit 2 active) and attempts at +9. A fresh game has none for any planet
         * but Dreadzone, so the level stops at an empty CHALLENGES menu. Marking the first one
         * available makes level entry (func_0046AC80's scan) pick and start it, as in retail.
         * OPENRAC_RAC4_CHALLENGE=0 keeps the empty menu. */
        const char* challenge = openrac_env_string("OPENRAC_RAC4_CHALLENGE");
        if (level <= 20 && (challenge == NULL || strcmp(challenge, "0") != 0)) {
            uint8_t* first = G(CHALLENGES + (gaddr)((level - 1) % 20) * CHALLENGE_BLOCK);
            if (first[8] == 0) {
                /* Retail's Catacrom arrival (savestate 17) has 7 for the running challenge (bit 0 exists,
                 * bit 1 available, bit 2 active) and 1 for each other challenge the planet defines; the
                 * CHALLENGES page lists the records with bit 0 set. Level entry adds bit 2. */
                first[8] = 3;
                first[9] = 0;
                /* The planet's own flags byte at +0x300 of its block: bit 0 exists, bit 1 available (Planet Select
                 * sets them when the planet unlocks; Dreadzone's is 3 from a new game), bit 3 campaign complete.
                 * A campaign win (func_L00_005DB7C0 -> func_L00_005DB970) only re-checks a planet's challenges
                 * (func_L00_005DBE48 sets bit 1 on the dread ones) when that byte has bit 1, so without it the
                 * dread challenges stayed padlocked after Valix's Let the Light Shine Through. */
                first[0x300] |= 3;
                /* Retail's counts, from a 100% save's blocks (a record the game keeps without bit 0 is not listed):
                 * Catacrom 7, Sarathos 7, Kronos 11, Shaar 7, Valix 6 (+1 unlisted), Orxon 6 (+1 unlisted), Torval 5,
                 * Stygia 4 (+3 unlisted), Maraxus 7, Ghost Station 4, Control Level 4 (its fourth is Defeat Gleeman Vox). */
                static const signed char counts[16] = {0, 0, 7, 0, 7, 11, 7, 6, 6, 0, 5, 4, 0, 7, 4, 4};
                const int defined = (level < 16 && counts[level] > 0) ? counts[level] : 1;
                /* Sarathos's table has seven: its fifth, Search and Destroy, is not listed in retail at the end of the
                 * planet (the dread challenges are Check Me Out and Swamp Fever) and black-screens when forced to start.
                 * Kronos's has eleven: seven campaign challenges, an eighth named "#" that black-screens when forced,
                 * then the dread ones (Night Flight, Inverted Action, Dark City Arenas). */
                const int hidden = level == 4 ? 4 : (level == 5 ? 7 : (level == 13 ? 4 : -1)); /* Maraxus's fifth, too */
                /* OPENRAC_RAC4_UNLOCK_CHALLENGES=1 (test aid): every defined challenge is available, so the pause
                 * menu's CHALLENGES page can start any of them (Sarathos's Puma and Landstalker ones). */
                const char* unlock = openrac_env_string("OPENRAC_RAC4_UNLOCK_CHALLENGES");
                const uint8_t others = (unlock != NULL && unlock[0] == '1') ? 3 : 1;
                for (int i = 1; i < defined; i++) {
                    if (i != hidden && first[i * 12 + 8] == 0) {
                        first[i * 12 + 8] = others;
                    }
                }
            }
        }
        /* The bot upgrades a player has by then: one byte each at 0x00171B80 (the save's copy;
         * func_0047D368 sets it and the level's bot block). Retail gives two as challenge rewards
         * (the challenge table's completion record, byte 4): the Hacker (7) for Catacrom's fourth
         * challenge ("Rise Up"), 9 for Sarathos's fourth. Without the Hacker the bots never offer D-pad Right
         * at a hacker orb, and Torval's first challenge (its forcefield orbs) cannot be finished. */
        if (level != 1 && level != 2 && level <= 20) {
            uint8_t* upgrades = G(BOT_UPGRADES);
            upgrades[7] = 1;
            if (level != 4) {
                upgrades[9] = 1;
            }
        }
        set_word(NEXT_LEVEL, (int32_t)level);
        set_word(FRONT_END_EXIT, 1);
    }
    /* The loading screen's picks (func_004F4E88): a byte per picture shown (0x00221F20, as many
     * as the word at 0x00220978 says, 4 for Dreadzone), never the one D_001DFC40.last names. Over
     * the title they hold the attract loop's picks, and with every other byte set and the free one
     * the last, its random pick never ends. A new game starts them clear. */
    memset(G(SEEN_PICTURES), 0, SEEN_PICTURES_BYTES);
}

/* func_004F24A8 (the boot program's copy): a level's number to the planet the loading screen
 * names (0 none, 1-4), through a jump table at 0x003D32B0 whose cases are 8-byte returns the
 * decompilation splits into functions of their own (func_004F24F8 1, func_004F2500 2,
 * func_004F2508 3, func_004F2510 4; 0x004F24F0 and func_004F2518 0). Translated, a jump to one of
 * those is a jump out of the function, which returned no value: levels 6, 7, 8, 10, 11, 13, 14 and
 * 15 then read through a bad pointer in func_00462160 (0x0205C110) at their load. */
int func_004F24A8__game(int a0);

int func_004F24A8(int a0) {
    if (openrac_guest_overlay() >= 0) {
        return func_004F24A8__game(a0); /* a level's copy: its own table and cases */
    }
    int32_t index = a0 - 1;
    if (GREF(int32_t, 0x0021EDD4u) == 0 && GREF(int32_t, 0x0021EDD8u) == 1) {
        index = a0 - 0x15; /* split screen's levels */
    }
    if ((uint32_t)index >= 15u) {
        return 0;
    }
    switch (GREF(uint32_t, 0x003D32B0u + 4u * (uint32_t)index)) {
    case 0x004F24F8u: return 1;
    case 0x004F2500u: return 2;
    case 0x004F2508u: return 3;
    case 0x004F2510u: return 4;
    default: return 0;
    }
}

/* TEMP (Kotor 2026-12-10, exit-pad black screen; a workaround until the real cause is found):
 * func_L00_005B2E70 and every level's copy of it (level 1's 0x0054D3A0) is the screen-fade step
 * (f12 = step): each player's fade (level 0's 0x00222190, level 1's 0x00222A50) goes up by the step
 * and it answers 1 once every fade has reached step + 1.0. After the first arena the exit pad's
 * controller (class 8355, state 14) calls it with 0.1 each frame and leaves state 14 on 1; retail
 * does so the frame the fade reaches 1.0. In the port another writer pulls the fade back below 1.0
 * within the frame and clamps it to exactly 1.0 after, so the step lands just short of 1.1 every
 * frame, 8355 stays in state 14 and the screen stays black (work/testteam/kotor_exit_pad_claude2.md).
 * Here every fade at 1.0 or above after the game's own step (1e-3 below for the round-to-zero
 * sums) counts as done. OPENRAC_RAC4_FADE_STRICT=1 turns this off. */
int func_L00_005B2E70__game(float a0);

int func_L00_005B2E70(float a0) {
    static int strict = -1;
    if (strict < 0) {
        strict = openrac_env_string("OPENRAC_RAC4_FADE_STRICT") != NULL;
    }
    const int done = func_L00_005B2E70__game(a0);
    if (done || strict) {
        return done;
    }
    const gaddr fade = openrac_relocate_level_data(0, 0x00222190u);
    const gaddr players = (gaddr)word(0x0021DDA4u);
    const int32_t count = players != 0 ? word(players) : 0;
    int reached = count > 0;
    for (int32_t i = 0; i < count && reached; i++) {
        float f;
        memcpy(&f, G(fade + 4u * (uint32_t)i), sizeof f);
        reached = f >= 1.0f - 1e-3f;
    }
    return reached;
}

/* OPENRAC_RAC4_SKIP_WAVES (a debug workaround, owner 2026-12-09): the first arena after Boot Camp spawns
 * no enemies yet (its node spawn tick, func_L01_0056C878, never feeds the pools), so its wave manager waits
 * forever. func_L01_0056B5B0 is that manager's idle check (each frame, a0 = its pvars): its wave nodes hang
 * off owner+0x3F0 (next at node+0x1AC), and a node is done when its progress bits (+0x178) cover its
 * required bits (+0x174). With the variable set, every node is marked done, so the waves end at once. */
int func_L01_0056B5B0__game(int a0);
int func_L01_0056B5B0(int a0) {
    static int skip = -1;
    if (skip < 0) {
        const char* v = openrac_env_string("OPENRAC_RAC4_SKIP_WAVES");
        skip = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    if (skip && a0 != 0 && (gaddr)a0 < 0x02000000u) {
        gaddr node = GREF(uint32_t, (gaddr)a0 + 0x3F0u);
        int marked = 0;
        for (int k = 0; k < 64 && node != 0 && node < 0x02000000u; ++k) {
            if (GREF(uint32_t, node + 0x178u) != GREF(uint32_t, node + 0x174u)) {
                GREF(uint32_t, node + 0x178u) = GREF(uint32_t, node + 0x174u);
                ++marked;
            }
            node = GREF(uint32_t, node + 0x1ACu);
        }
        if (marked != 0) {
            fprintf(stderr, "[info] OPENRAC_RAC4_SKIP_WAVES: %d wave(s) of the manager at %08x marked done\n",
                    marked, (unsigned)a0);
        }
    }
    return func_L01_0056B5B0__game(a0);
}


/* func_00155AE0, the multiplayer levels' SIF command setup (func_00460240 calls it as the front end
 * leaves for a level from 40 on, e.g. 41): once (its flag 0x0016FC40), it fills the client record at
 * 0x001BB840, adds a handler for SIF command 0x80000018, sends command 0x80000001 to the IOP and spins
 * until the IOP sets SIF register 1 (sceSifGetSreg(1), the word 0x001A6244), then adds a handler for
 * 0x80000014 (which clears the flag and the register again). The port has no IOP, so the register
 * never changes and the front end hung there (level 41, frame ~100). Here the flag and the record's
 * first word are set as retail sets them and nothing is sent or waited for. */
int func_00155AE0(int mode) {
    (void)mode;
    if (word(0x0016FC40u) == 0) {
        set_word(0x0016FC40u, 1);
        set_word(0x001BB840u, 1);
    }
    return 0;
}
