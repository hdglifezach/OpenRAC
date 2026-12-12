/* SPDX-License-Identifier: GPL-3.0-or-later
 * The test menu's Deadlocked side (OPENRAC_TEST_MENU=1; game/common/frontend/test_menu.h draws it):
 * the planets and arenas in story order with their challenges' retail names, a start that sends
 * the game straight into a picked challenge, and the God mode / Infinite ammo switches.
 *
 * A start does what OPENRAC_RAC4_NEXT=FRAME:LEVEL with the challenge records does (program.c), at
 * any time: the planet's 12-byte challenge records (its 0x304-byte block at 0x001F87F0, status at
 * +8) get the picked one 3 (exists + available) and every other one the planet defines 1 (exists),
 * so level entry's scan (func_0046AC80) picks and starts the picked one; the planet's own flags
 * byte (+0x300) gets bits 0-1. Over the front end the next level word and its exit flag are set (as
 * request_level_change, func_0045CA60, does). Inside a level start answers 2 and the menu starts the
 * game again with the pick (OPENRAC_TEST_MENU_START), which is then done over the front end.
 * Once the picked challenge runs (bit 2, active), the other records go back to what they were, at
 * least 3, so the pause menu's CHALLENGES page lists and starts them all.
 *
 * God mode: the hero's health float (player + 0x2E20; level 1's player is at 0x00368F60, the other
 * levels' player block lies lower, as the hero's place does in program.c) is put back to its
 * maximum (player + 0x2F24) every tick. Infinite ammo: every owned weapon slot's ammo halfword
 * (0x44-byte slots from 0x001D49C0, +0 level halfword, 0xFFFF = not owned, +2 ammo) is kept at the
 * most it held since the switch went on (work/testteam/lane_weaponup.md: only the halfword). */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "openrac/game_host.h"
#include "openrac/guest.h"
#include "openrac/host_env.h"
#include "openrac/test_menu_host.h"

#define CURRENT_LEVEL 0x0021DE10u
#define NEXT_LEVEL 0x002212E0u
#define FRONT_END_EXIT 0x0021EDBCu
#define SEEN_PICTURES 0x00221F20u
#define CHALLENGES 0x001F87F0u
#define CHALLENGE_BLOCK 0x304u
#define RECORD 12u
#define BOT_UPGRADES 0x00171B80u
#define HEALTH_L1 0x0036BD80u
#define HEALTH_TO_MAX 0x104u
#define WEAPON_SLOTS 0x001D49C0u
#define WEAPON_SLOT 0x44u
#define SLOTS 16


#define MAX_CHALLENGES 12

typedef struct place {
    const char* name;
    int level;   /* 0: none the menu can start (the tournaments run in the Battledome, level 1) */
    int records; /* records the planet defines (retail's counts) */
    int hidden;  /* a record not listed in retail (and black-screens when forced), or -1 */
    const char* note;
    const char* names[MAX_CHALLENGES];
    const char* kinds[MAX_CHALLENGES];
} place;

#define C "campaign"
#define F "finale"
#define D "dread"

static const place places[] = {
    {"Battledome (DreadZone Station)", 0, 0, -1, "arena: not in v1", {0}, {0}},
    {"Catacrom Four", 2, 7, -1, NULL,
     {"Valley of Heroes", "On the Prowl", "All Aboard the Landstalker", "Rise Up", "Hoverbike Madness",
      "Destruction Derby", "Monuments of Death"},
     {C, C, C, F, D, D, D}},
    {"Sarathos", 4, 7, 4, NULL,
     {"Alien Soil", "Sarathos Sprint", "Where the Leviathans Roam", "King of the Leviathans", "Check Me Out",
      "Swamp Fever"},
     {C, C, C, F, D, D}},
    {"Kronos", 5, 11, 7, NULL,
     {"Infiltrate the Cathedral", "Introducing Shellshock", "Enemies are Such a Grind",
      "Infiltrate the Cathedral, Part 2", "Shellshock Returns!", "Fight to the Cathedral",
      "Showdown with Shellshock", "Night Flight", "Inverted Action", "Dark City Arenas"},
     {C, C, C, C, C, C, F, D, D, D}},
    {"Avenger Tournament", 0, 0, -1, "tournament: not in v1", {0}, {0}},
    {"Shaar", 6, 7, -1, NULL,
     {"Return to the Deathbowl", "Landstalker Stalkin'", "As the Wrench Turns", "Assault on the Frozen Tundra",
      "Shoot to Kill", "Whack-A-Swarmer", "Robots in a Barrel"},
     {C, C, F, D, D, D, D}},
    {"Orxon", 8, 6, -1, NULL,
     {"Labyrinth of Death", "Node Overload", "Refinery Ambush", "Chains of Villainy", "Swarming the Gauntlet",
      "Scoring with the Blarg"},
     {C, C, C, F, D, D}},
    {"Crusader Tournament", 0, 0, -1, "tournament: not in v1", {0}, {0}},
    {"The Valix Belt", 7, 6, -1, NULL,
     {"Lost and Found", "Space Ace", "Power Up!", "Let the Light Shine Through", "Time Extension!",
      "Your Land is My Land"},
     {C, C, C, F, D, D}},
    {"Planet Torval", 10, 5, -1, NULL,
     {"Hoverbike or Bust", "Seek and Destroy", "The Turn On", "Blast of Fresh Air", "Turret Trouble"},
     {C, C, C, F, D}},
    {"Vindicator Tournament", 0, 0, -1, "tournament: not in v1", {0}, {0}},
    {"Stygia", 11, 4, -1, NULL,
     {"Junking the Jammers", "Energy Collector", "Shields Up!", "Shield Survival"},
     {C, C, C, F}},
    {"Maraxus", 13, 6, -1, NULL,
     {"Jail Break", "Total Control", "Leave No Man Behind", "Showdown in Delta Block", "Speed Trap",
      "Spider on a Wire"},
     {C, C, C, F, D, D}},
    {"Liberator Tournament", 0, 0, -1, "tournament: not in v1", {0}, {0}},
    {"Ghost Station", 14, 4, -1, NULL,
     {"The Grinding Chase", "Running the Gauntlet", "Prison Break", "Escape"},
     {C, C, C, F}},
    {"DreadZone Control Level", 15, 3, -1, NULL,
     {"Destroy the East Generator", "Destroy the West Generator", "Destroy the Central Core"},
     {C, C, F}},
};

#undef C
#undef F
#undef D

#define PLACES ((int)(sizeof places / sizeof places[0]))

static int challenge_count(const place* p) {
    return p->level == 0 ? 0 : p->records - (p->hidden >= 0 ? 1 : 0);
}

static int record_of(const place* p, int challenge) {
    return p->hidden >= 0 && challenge >= p->hidden ? challenge + 1 : challenge;
}

static uint8_t* block_of(int level) {
    return (uint8_t*)G(CHALLENGES + (gaddr)((level - 1) % 20) * CHALLENGE_BLOCK);
}

static const char* place_name(int i) {
    return i >= 0 && i < PLACES ? places[i].name : "";
}

static int challenges(int i) {
    return i >= 0 && i < PLACES ? challenge_count(&places[i]) : 0;
}

static const char* challenge_name(int i, int c) {
    return c >= 0 && c < challenges(i) ? places[i].names[c] : "";
}

static const char* challenge_kind(int i, int c) {
    return c >= 0 && c < challenges(i) ? places[i].kinds[c] : "";
}

static const char* place_note(int i) {
    return i >= 0 && i < PLACES ? places[i].note : NULL;
}

/* A start waiting for its challenge to run, to give the other records back. */
static struct {
    int level, record, records, hidden;
    long ticks, in_level;
    uint8_t before[MAX_CHALLENGES];
} pending;

static int start(int i, int c) {
    if (c < 0 || c >= challenges(i)) {
        return 0;
    }
    const place* p = &places[i];
    const int level = p->level;
    const int wanted = record_of(p, c);
    uint8_t* block = block_of(level);
    const int overlay = openrac_game_loaded_overlay();
    if (overlay != OPENRAC_OVERLAY_EXE) {
        /* Inside a level there is no safe way out from here (its own request_level_change, called from
         * the window's hook, read the next level's place from an unfilled table or crashed in the WAD
         * loader), so the menu starts the game again with the pick, done then over the front end. */
        return 2;
    }
    pending.level = level;
    pending.record = wanted;
    pending.records = p->records;
    pending.hidden = p->hidden;
    pending.ticks = 0;
    pending.in_level = 0;
    for (int r = 0; r < p->records && r < MAX_CHALLENGES; r++) {
        pending.before[r] = block[r * RECORD + 8];
        if (r == p->hidden) {
            continue;
        }
        /* A later challenge did not start straight in (Kronos's second: level entry still ran record 0),
         * so for one the planet starts at its first with every challenge available, for Pause >
         * CHALLENGES (as OPENRAC_RAC4_UNLOCK_CHALLENGES=1). */
        block[r * RECORD + 8] = (r == wanted || wanted != 0) ? 3 : 1;
    }
    block[wanted * RECORD + 9] = 0; /* attempts */
    block[0x300] |= 3;              /* the planet exists and is available */
    /* The bot upgrades a player has by then (program.c): the Hacker (7), and 9 after Sarathos. */
    if (level != 2) {
        uint8_t* upgrades = (uint8_t*)G(BOT_UPGRADES);
        upgrades[7] = 1;
        if (level != 4) {
            upgrades[9] = 1;
        }
    }
    fprintf(stderr, "[info] rac4 test menu: %s, challenge %d \"%s\" (record %d of level %d), from %s %d\n",
            p->name, c + 1, p->names[c], wanted, level,
            overlay == OPENRAC_OVERLAY_EXE ? "the front end" : "level", overlay);
    {
        const int32_t next = level, one = 1;
        memcpy(G(NEXT_LEVEL), &next, 4);
        memcpy(G(FRONT_END_EXIT), &one, 4);
        memset(G(SEEN_PICTURES), 0, 4);
    }
    return wanted == 0 ? 1 : 3;
}

/* A pick for the game started again after loading the card's slot: made as the front end leaves. */
static struct {
    int place, challenge;
} after_load = {-1, -1};

static int start_after_load(int i, int c) {
    after_load.place = i;
    after_load.challenge = c;
    return 1;
}

/* Each VIF1 chain and tick over the front end (program.c's probe, tick): while a pick waits for the
 * loaded save, the next level word is held at the pick's level, so the save leaves for it (Load
 * Game does not go through request_level_change). */
void rac4_test_menu_front_end_probe(void) {
    if (after_load.place < 0 || openrac_game_loaded_overlay() != OPENRAC_OVERLAY_EXE
        || after_load.challenge >= challenges(after_load.place)) {
        return;
    }
    const int32_t level = places[after_load.place].level;
    memcpy(G(NEXT_LEVEL), &level, 4);
}

/* program.c, as the front end leaves for a level (func_001579A0, before the program is copied): the
 * pick's records go on top of the loaded save. */
void rac4_test_menu_leaving_front_end(void) {
    if (after_load.place < 0 || openrac_game_loaded_overlay() != OPENRAC_OVERLAY_EXE) {
        return;
    }
    const int i = after_load.place, c = after_load.challenge;
    after_load.place = after_load.challenge = -1;
    int32_t current;
    memcpy(&current, G(CURRENT_LEVEL), 4);
    fprintf(stderr, "[info] rac4 test menu: the loaded save leaves the front end for level %d (pick: level %d)\n",
            (int)current, places[i].level);
    if (c >= 0 && c < challenges(i) && current == places[i].level) {
        start(i, c);
    }
}

/* func_0045CA60, the front end's request_level_change (libraries.tsv wrap): in a game the menu
 * started again after loading the card's slot, the save's own request (its level, after the load)
 * is turned into the pick's, with the pick's records set as start does, so the player arrives with
 * his own weapons and unlocks. (Swapped later, in func_001579A0, the front end had already queued
 * the save level's program.) */
void func_0045CA60__game(int a0, int a1, int a2);

void func_0045CA60(int a0, int a1, int a2) {
    if (after_load.place >= 0 && a0 >= 1 && openrac_game_loaded_overlay() == OPENRAC_OVERLAY_EXE) {
        const int i = after_load.place, c = after_load.challenge;
        after_load.place = after_load.challenge = -1;
        if (c >= 0 && c < challenges(i)) {
            start(i, c);
            fprintf(stderr, "[info] rac4 test menu: the loaded save asks for level %d; sent to level %d instead\n", a0,
                    places[i].level);
            a0 = places[i].level;
        }
    }
    func_0045CA60__game(a0, a1, a2);
}

/* The loaded level's player health float, or 0 when the level's player block is not known. */
static gaddr health_of(int level) {
    switch (level) {
    case 1: return HEALTH_L1;
    case 2: return HEALTH_L1 - 0x3480u;
    case 4: return HEALTH_L1 - 0x3500u;
    case 5: return HEALTH_L1 - 0x30C0u;
    case 7: return HEALTH_L1 - 0x3640u;
    case 10: return HEALTH_L1 - 0x32C0u;
    /* From the hero's place in the player block (OG's level dumps: 6 0x22CEB0, 8 0x22CD20, 13 0x22D020,
     * 14 0x22CEE0) + 0x13BAA0, as level 1's 0x2302E0 -> 0x36BD80. */
    case 6: return 0x0022CEB0u + 0x13BAA0u;
    case 8: return 0x0022CD20u + 0x13BAA0u;
    case 13: return 0x0022D020u + 0x13BAA0u;
    case 14: return 0x0022CEE0u + 0x13BAA0u;
    default: break;
    }
    if (level < 1 || level > 20) {
        return 0;
    }
    /* Not measured: the place hostgen's pairing of level 1's data gives (checked against the six
     * above in the log once per level). */
    return openrac_relocate_level_data(1, HEALTH_L1);
}

static int plausible(float v) {
    return v > 0.0f && v <= 1000.0f;
}

static void god_mode(int overlay) {
    static int logged = -2;
    const gaddr at = health_of(overlay);
    if (at == 0) {
        return;
    }
    float health, most;
    memcpy(&health, G(at), 4);
    memcpy(&most, G(at + HEALTH_TO_MAX), 4);
    if (logged != overlay) {
        logged = overlay;
        fprintf(stderr, "[info] rac4 test menu: god mode on level %d: health at 0x%08x (%g of %g), level 1's mapped: 0x%08x\n",
                overlay, (unsigned)at, (double)health, (double)most,
                (unsigned)openrac_relocate_level_data(1, HEALTH_L1));
    }
    /* Kept at the most it held on this level (the owner took damage on Torval with only the
     * +0x104 field as the target), at least that field when it looks like a health. */
    static float best = 0.0f;
    static int best_level = -2;
    static int restores_logged = -2;
    if (best_level != overlay) {
        best_level = overlay;
        best = 0.0f;
    }
    if (plausible(health) && health > best) {
        best = health;
    }
    float target = best;
    if (plausible(most) && most > target && most <= 1000.0f) {
        target = most;
    }
    if (plausible(health) && health < target) {
        memcpy(G(at), &target, 4);
        if (restores_logged != overlay) {
            restores_logged = overlay;
            fprintf(stderr, "[info] rac4 test menu: god mode put health back %g -> %g (level %d)\n",
                    (double)health, (double)target, overlay);
        }
    }
}

static void infinite_ammo(int on, int overlay) {
    static uint16_t most[SLOTS];
    static int was_on, level = -2;
    if (!on) {
        was_on = 0;
        return;
    }
    if (!was_on || level != overlay) {
        memset(most, 0, sizeof most);
        was_on = 1;
        level = overlay;
    }
    for (int k = 0; k < SLOTS; k++) {
        const gaddr slot = WEAPON_SLOTS + (gaddr)k * WEAPON_SLOT;
        uint16_t owned, ammo;
        memcpy(&owned, G(slot), 2);
        memcpy(&ammo, G(slot + 2), 2);
        if (owned >= 100) {
            continue; /* 0xFFFF: not owned */
        }
        if (ammo > most[k]) {
            most[k] = ammo;
        } else if (ammo < most[k]) {
            memcpy(G(slot + 2), &most[k], 2);
            static int ammo_logged = -2;
            if (ammo_logged != overlay) {
                ammo_logged = overlay;
                fprintf(stderr, "[info] rac4 test menu: infinite ammo put slot %d back %u -> %u (level %d)\n", k,
                        (unsigned)ammo, (unsigned)most[k], overlay);
            }
        }
    }
}

static void tick(int god, int ammo) {
    const int overlay = openrac_game_loaded_overlay();
    rac4_test_menu_front_end_probe();
    if (pending.level > 0) {
        ++pending.ticks;
        if (overlay == pending.level) {
            ++pending.in_level;
        }
        uint8_t* block = block_of(pending.level);
        const int running = overlay == pending.level && (block[pending.record * RECORD + 8] & 4) != 0;
        /* Some challenges (Kronos's Introducing Shellshock) wait at a briefing for Cross before their
         * record turns active: after 2400 ticks on the level the others are listed anyway. */
        if (running || pending.in_level > 2400 || pending.ticks > 20000) {
            for (int r = 0; r < pending.records && r < MAX_CHALLENGES; r++) {
                if (r == pending.record || r == pending.hidden) {
                    continue;
                }
                const uint8_t was = pending.before[r];
                block[r * RECORD + 8] = was <= 1 ? 3 : was;
            }
            /* The level's challenge index word (OG: planets 0x0021EA58, the station 0x0021EBD8). */
            int32_t index;
            memcpy(&index, G(pending.level == 1 ? 0x0021EBD8u : 0x0021EA58u), 4);
            fprintf(stderr,
                    "[info] rac4 test menu: %s on level %d after %ld ticks (challenge index word %d, picked "
                    "record %d); the other challenges listed again\n",
                    running ? "the challenge runs" : "not marked active yet", pending.level, pending.ticks,
                    (int)index, pending.record);
            pending.level = 0;
        }
    }
    if (overlay == OPENRAC_OVERLAY_EXE || overlay < 1 || overlay > 20) {
        infinite_ammo(0, overlay);
        return;
    }
    if (god) {
        god_mode(overlay);
    }
    infinite_ammo(ammo, overlay);
}

static const openrac_test_menu_game game = {
    .places = PLACES,
    .place_name = place_name,
    .challenges = challenges,
    .challenge_name = challenge_name,
    .challenge_kind = challenge_kind,
    .place_note = place_note,
    .start = start,
    .start_after_load = start_after_load,
    .tick = tick,
};

/* From rac4_install_front_end (program.c). */
void rac4_test_menu_install(void) {
    const char* v = openrac_env_string("OPENRAC_TEST_MENU");
    if (v != NULL && v[0] == '1') {
        openrac_game_test_menu = &game;
        fprintf(stderr, "[info] rac4 test menu: on (press L or Select+R1 in game)\n");
    }
}
