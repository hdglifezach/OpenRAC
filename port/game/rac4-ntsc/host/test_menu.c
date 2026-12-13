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
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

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
    int level;   /* 1: DreadZone Station (its own challenges and the tournaments, in the Battledome) */
    int records; /* records the planet defines (retail's counts); for the station, challenges listed */
    int hidden;  /* a record not listed in retail (and black-screens when forced), or -1 */
    const char* note;
    const char* names[MAX_CHALLENGES];
    const char* kinds[MAX_CHALLENGES];
    /* The station's challenge index words (lane_og_tournaments.md: the game's name table, index =
     * name position + 6; Ace Hardlight 0x27); the planets' index is their record. */
    int index[MAX_CHALLENGES];
} place;

#define C "campaign"
#define F "finale"
#define D "dread"

static const place places[] = {
    /* The Battledome's dread challenges: index words 10 and 11, their names' places in the name table
     * (+6, as the tournaments'; 2, 3 and 7 were tried before: list positions, not indices). Held through
     * the hub's entry from the owner's save, 10 starts the ROUND /10 arena and 11 the green-lit one whose
     * health drains (box runs gi10/gi11, 2026-12-12). */
    {"Battledome (DreadZone Station)", 1, 2, -1, "needs the save (OPENRAC_TEST_MENU_SLOT)",
     {"Grist for the Mill", "The Big Sleep"}, {D, D}, {10, 11}},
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
    {"Avenger Tournament", 1, 5, -1, "needs the save (OPENRAC_TEST_MENU_SLOT)",
     {"Manic Speed Demon", "The Tower of Power", "Climb the Tower of Power", "Perfect Chrome Finish",
      "Close and Personal"},
     {C, C, F, D, D}, {13, 9, 15, 12, 14}},
    {"Shaar", 6, 7, -1, NULL,
     {"Return to the Deathbowl", "Landstalker Stalkin'", "As the Wrench Turns", "Assault on the Frozen Tundra",
      "Shoot to Kill", "Whack-A-Swarmer", "Robots in a Barrel"},
     {C, C, F, D, D, D, D}},
    {"Orxon", 8, 6, -1, NULL,
     {"Labyrinth of Death", "Node Overload", "Refinery Ambush", "Chains of Villainy", "Swarming the Gauntlet",
      "Scoring with the Blarg"},
     {C, C, C, F, D, D}},
    {"Crusader Tournament", 1, 4, -1, "needs the save (OPENRAC_TEST_MENU_SLOT)",
     {"Static Deathtrap", "Zombie Attack", "Heavy Metal", "Endzone"}, {C, D, D, D}, {17, 16, 19, 20}},
    {"The Valix Belt", 7, 6, -1, NULL,
     {"Lost and Found", "Space Ace", "Power Up!", "Let the Light Shine Through", "Time Extension!",
      "Your Land is My Land"},
     {C, C, C, F, D, D}},
    {"Planet Torval", 10, 5, -1, NULL,
     {"Hoverbike or Bust", "Seek and Destroy", "The Turn On", "Blast of Fresh Air", "Turret Trouble"},
     {C, C, C, F, D}},
    {"Vindicator Tournament", 1, 1, -1, "needs the save (OPENRAC_TEST_MENU_SLOT)",
     {"Murphy's Law"}, {C}, {21}},
    {"Stygia", 11, 4, -1, NULL,
     {"Junking the Jammers", "Energy Collector", "Shields Up!", "Shield Survival"},
     {C, C, C, F}},
    /* Seven records: the fifth, "Project Desert Swarm", is not in retail's list (its CHALLENGES page shows it
     * at index 4, before Speed Trap; picked, it black-screens), as Sarathos's fifth and Kronos's eighth. */
    {"Maraxus", 13, 7, 4, NULL,
     {"Jail Break", "Total Control", "Leave No Man Behind", "Showdown in Delta Block", "Speed Trap",
      "Spider on a Wire"},
     {C, C, C, F, D, D}},
    {"Liberator Tournament", 1, 1, -1, "needs the save (OPENRAC_TEST_MENU_SLOT)",
     {"Ace Hardlight Battle"}, {F}, {39}},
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
    if (p->level == 1) {
        return p->index[challenge];
    }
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
    int place, dread, route_given; /* the menu's place; a dread pick, picked at Planet Select */
    long ticks, in_level;
    uint8_t before[MAX_CHALLENGES];
} pending;

static int loading_save; /* the pick is made on top of the card's loaded save (after_load) */

static int start(int i, int c) {
    if (c < 0 || c >= challenges(i)) {
        return 0;
    }
    if (places[i].level == 1 && !loading_save && openrac_game_loaded_overlay() == OPENRAC_OVERLAY_EXE) {
        /* The station from the front end without a save is a new game (the opening, then the hub). */
        fprintf(stderr, "[info] rac4 test menu: %s needs the save (OPENRAC_TEST_MENU_SLOT)\n", places[i].name);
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
    pending.place = i;
    pending.dread = strcmp(p->kinds[c], "dread") == 0 && level != 1;
    pending.route_given = 0;
    if (level == 1) {
        /* The station's records stay the save's; its index word picks the challenge (OG's recipe). */
        pending.records = 0;
        fprintf(stderr, "[info] rac4 test menu: %s, \"%s\" (station index %d)\n", p->name, p->names[c], wanted);
        return 1;
    }
    for (int r = 0; r < p->records && r < MAX_CHALLENGES; r++) {
        pending.before[r] = block[r * RECORD + 8];
        if (r == p->hidden) {
            continue;
        }
        /* Level entry starts record 0 whatever the records say; the held index word (hold_index) picks
         * the challenge. The other records keep the save's status (bit 0 "exists" added): setting them
         * to 1 undid the completed campaign of a finished save, which locks the planet's dread
         * challenges, so a dread pick stopped at the CHALLENGES menu (launcher sweep, 2026-12-12). */
        block[r * RECORD + 8] = r == wanted ? 3 : (uint8_t)(pending.before[r] | 1);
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
    return 1;
}

/* The level's challenge index word (level 1's 0x0021EBD8, relocated: 0x0021EA58 on the planets),
 * held at the pick from the program's copy through level entry (OG: retail level entry starts
 * record 0 unless the word is held), and the outcome word beside it (+4: 1 won, 2 lost). */
#define INDEX_WORD_L1 0x0021EBD8u
#define OUTCOME_WORD_L1 0x0021EBDCu
#define RESULTS_MODE 0x0021DDB4u /* 4: the results screen */
#define HOLD_TICKS 400

static void hold_index(int overlay) {
    if (pending.level <= 0 || overlay != pending.level || pending.in_level > HOLD_TICKS) {
        return;
    }
    const int32_t index = pending.record;
    memcpy(G(openrac_relocate_level_data(1, INDEX_WORD_L1)), &index, 4);
}

/* program.c, as soon as the next program is copied in (func_001579A0): the index from the start. */
void rac4_test_menu_program_loaded(void) {
    hold_index(openrac_game_loaded_overlay());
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
        loading_save = 1;
        start(i, c);
        loading_save = 0;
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

/* ---- Kill all enemies ----
 * Through the game's own damage path: mobyCollDamageDirect (level 0's func_L00_005E8398; libdl's
 * name) queues a hit in the game's 64-entry damage ring and puts its index in the moby's damage
 * slot (+0x2C); the moby's own update then takes it as it takes a weapon hit, so wave managers,
 * kill counters, drops and death triggers see a real kill. The hit is Ratchet's (damager = his moby,
 * flags 0x801 as a Dual Viper shot); he, his bots, what he rides and the Battledome's lava tiles are skipped, and
 * whatever does not take damage from him takes none; bosses in a phase that takes none take none. Every live moby with
 * pvars gets one, at most 40 a tick (the ring holds 64), over the level's moby list (level 0's first
 * / end words 0x00222454 / 0x00222470, 0x100-byte mobys; state +0x20, -1 ends the list). Two passes,
 * then ten follow-ups over the mobys hit (one a second): one still alive whose hit is gone (taken
 * without dying, or lost before it could take it) is hit again, and the last says what still lives. */
#define MOBY_FIRST_L00 0x00222454u
#define MOBY_END_L00 0x00222470u
#define MOBY_SIZE 0x100u
#define MOBY_STATE 0x20u
#define MOBY_DAMAGE_SLOT 0x2Cu
#define MOBY_PVARS 0xACu
#define MOBY_CLASS 0xBCu
#define DAMAGE_DIRECT_L00 0x005E8398u
/* The damage ring (level 0's 0x0023EBC0, 64 entries of 0x40 bytes: +0x20 damager, +0x24 flags, +0x2C
 * damage, +0x3C the moby hit; func_L00_005E8398 / 005E8490 fill it, the next entry's index at level
 * 0's 0x0023EB54). */
#define DAMAGE_RING_L00 0x0023EBC0u
#define DAMAGE_ENTRY 0x40u
#define DAMAGE_ENTRIES 64u
#define DAMAGE_TARGET 0x3Cu
#define KILLS_PER_TICK 40
/* After the two passes the mobys hit are looked at again every FOLLOW_EVERY ticks, FOLLOW_UPS times:
 * one still alive whose hit is no longer waiting for it is hit again (see hit_waiting). */
#define FOLLOW_UPS 10
#define FOLLOW_EVERY 60
#define TRACKED 1024
/* Never hit: Ratchet's two combat bots (class 9867) and the Battledome's lava tiles and spikes (8432,
 * the path to the dome). The blasts of the enemies dying around the bots are kept off them too
 * (bot_covered). */
static int spared(int16_t cls) {
    return cls == 9867 || cls == 8432;
}
#define KILL_RAM_END 0x02000000u

static struct {
    int passes;       /* passes over the list still to make */
    gaddr next;       /* the next moby of this pass */
    gaddr in;         /* the hit (MobyColDamageIn) in guest memory */
    int hit, level, near_logged;
    int follow_ups;   /* looks at the mobys hit still to make */
    long follow_wait; /* ticks to the next one */
    int follow_next;  /* the next tracked moby of the look under way (-1: none under way) */
    int rehit;        /* mobys hit again by the follow-ups */
    int tracked;      /* the mobys hit, with their class and pvars (to see one die and its place reused) */
    gaddr moby[TRACKED], pvars[TRACKED];
    int16_t cls[TRACKED];
    uint8_t hits[TRACKED];      /* the hits it got from kill all */
} kill;

/* Mobys that do not take hits in their state: hit at least twice and still holding a slot at a follow-up
 * (a moby that takes a hit empties its slot, dead or not). An Alien Soil swarmer (class 9215) in state 3
 * stays in that state while its slot is not 0xFF, so every hit there stalled it on the spot (box run
 * v_sar2: seven swarmers in state 3 around Ratchet at f15000, slots 26-32, no ring entry naming them).
 * Its slot is emptied and it is not hit again until its state changes or REFUSED_TICKS pass (a moby
 * that only sleeps off screen gets its turn again later). */
#define REFUSED 64
#define REFUSED_TICKS 600
static struct {
    gaddr moby[REFUSED];
    int8_t state[REFUSED];
    long until[REFUSED];
    int count, logged;
    long now;
} refused;

static int refusing(gaddr m) {
    const int8_t st = (int8_t)*(uint8_t*)G(m + MOBY_STATE);
    for (int i = 0; i < refused.count; i++) {
        if (refused.moby[i] != m) {
            continue;
        }
        if (refused.state[i] == st && refused.now < refused.until[i]) {
            return 1;
        }
        refused.moby[i] = refused.moby[--refused.count];
        refused.state[i] = refused.state[refused.count];
        refused.until[i] = refused.until[refused.count];
        return 0;
    }
    return 0;
}

static void refuse(gaddr m) {
    *(uint8_t*)G(m + MOBY_DAMAGE_SLOT) = 0xFFu;
    if (refused.count < REFUSED) {
        refused.moby[refused.count] = m;
        refused.state[refused.count] = (int8_t)*(uint8_t*)G(m + MOBY_STATE);
        refused.until[refused.count] = refused.now + REFUSED_TICKS;
        ++refused.count;
    }
    if (refused.logged < 8) {
        ++refused.logged;
        int16_t cls;
        memcpy(&cls, G(m + MOBY_CLASS), 2);
        fprintf(stderr, "[info] rac4 test menu: kill all: moby 0x%08x class %d state %d does not take its hit; slot emptied, spared in that state\n",
                (unsigned)m, (int)cls, (int)*(int8_t*)G(m + MOBY_STATE));
    }
}

/* A planet's dread challenge does not start at level entry (the index word is the pick's, but the
 * level comes up at Planet Select, launcher sweep 2026-12-12; retail starts them from the planet's
 * CHALLENGES page). The fast load picks it there: Planet Select's rows are the menu's places in
 * story order, and the planet's CHALLENGES page opens on the held index's challenge. */
static int planet_select_row(void) {
    if (pending.level <= 0 || !pending.dread || pending.route_given
        || openrac_game_loaded_overlay() != pending.level || pending.in_level < 300 || pending.in_level > 1200) {
        return -1;
    }
    /* Only while a menu is up (mode word 3: Planet Select); a level that started the pick itself plays on. */
    int32_t mode;
    memcpy(&mode, G(0x0021DDB4u), 4);
    if (mode != 3) {
        return -1;
    }
    pending.route_given = 1;
    fprintf(stderr, "[info] rac4 test menu: dread challenge: picked at Planet Select (row %d)\n", pending.place);
    return pending.place;
}

static void kill_all(void) {
    kill.passes = 2; /* a second pass catches what the first one's deaths spawned */
    kill.next = 0;
    kill.hit = 0;
    kill.rehit = 0;
    kill.tracked = 0;
    kill.follow_ups = 0;
    kill.follow_next = -1;
    kill.level = openrac_game_loaded_overlay();
    fprintf(stderr, "[info] rac4 test menu: kill all enemies on level %d\n", openrac_game_loaded_overlay());
}

static int32_t word_at(gaddr at) {
    int32_t v;
    memcpy(&v, G(at), 4);
    return v;
}

/* 1 while the moby's damage slot holds a hit its update has not taken yet: the slot's ring entry still
 * names it. A slot whose entry the ring has since given to another moby is stale, no hit at all: a moby
 * hit while it takes no damage yet (an Alien Soil swarmer still rising from the soil, class 9215 state
 * 3) keeps the slot until later hits reuse the entry, and then never takes it (func_L00_005684C0 and the
 * like answer "no hit" for an entry naming another moby and leave the slot as it is). The game's own
 * hits give such a moby a new entry (func_L00_005E8398 does when the entry names another), and so does
 * kill all now; before, it took every slot but 0xFF for a hit waiting and never hit those mobys again
 * (invulnerable "ghosts" after B was pressed while a wave spawned). */
static int hit_waiting(gaddr ring, gaddr m) {
    const uint8_t slot = *(uint8_t*)G(m + MOBY_DAMAGE_SLOT);
    if (slot == 0xFFu || slot >= DAMAGE_ENTRIES) {
        return 0;
    }
    return (gaddr)word_at(ring + slot * DAMAGE_ENTRY + DAMAGE_TARGET) == m;
}

/* Ratchet's moby: the one standing where the hero is (openrac_game_hero), else the first live moby of
 * his class. */
static gaddr hero_moby(gaddr first, gaddr end) {
    /* Ratchet's class: 9207 in the level 1, 6, 8, 11, 13 and 14 dumps; a level whose hero block is known
     * corrects it if it ever differs. It finds him where his place is not known or is not his moby's
     * (Stygia's place sits 0.3 below the moby while he hovers). */
    static int16_t hero_class = 9207;
    float place[3], turn[3];
    int32_t state;
    if (openrac_game_hero == NULL || !openrac_game_hero(place, turn, &state)) {
        for (gaddr m = first; hero_class >= 0 && m < end; m += MOBY_SIZE) {
            const int8_t st = (int8_t)*(uint8_t*)G(m + MOBY_STATE);
            if (st == -1) {
                break;
            }
            int16_t cls;
            memcpy(&cls, G(m + MOBY_CLASS), 2);
            if (st >= 0 && cls == hero_class) {
                return m;
            }
        }
        return 0;
    }
    for (gaddr m = first; m < end; m += MOBY_SIZE) {
        const int8_t st = (int8_t)*(uint8_t*)G(m + MOBY_STATE);
        if (st == -1) {
            break;
        }
        float p[3];
        memcpy(p, G(m + 0x10u), sizeof p);
        if (st >= 0 && p[0] == place[0] && p[1] == place[1] && p[2] == place[2]) {
            memcpy(&hero_class, G(m + MOBY_CLASS), 2);
            return m;
        }
    }
    for (gaddr m = first; hero_class >= 0 && m < end; m += MOBY_SIZE) { /* mid-respawn or a scene */
        const int8_t st = (int8_t)*(uint8_t*)G(m + MOBY_STATE);
        if (st == -1) {
            break;
        }
        int16_t cls;
        memcpy(&cls, G(m + MOBY_CLASS), 2);
        if (st >= 0 && cls == hero_class) {
            return m;
        }
    }
    return 0;
}

static void track(gaddr m, int16_t cls) {
    for (int i = 0; i < kill.tracked; i++) {
        if (kill.moby[i] == m) {
            return;
        }
    }
    if (kill.tracked < TRACKED) {
        kill.moby[kill.tracked] = m;
        kill.pvars[kill.tracked] = (gaddr)word_at(m + MOBY_PVARS);
        kill.cls[kill.tracked] = cls;
        kill.hits[kill.tracked] = 1;
        ++kill.tracked;
    }
}

/* The EMP shield of the stalker turrets (base class 10018 with its head class 8428: Catacrom's Valley of
 * Heroes, the Control Level's generator turrets, the Battledome dome). The base's update
 * (func_L01_004FE788) asks func_L01_004FDCE0 whether the shield is up: the base's pvars +0x254 name its
 * head (class 0x20EC), the base's pvars +0x281 is set (it has a shield), the head's pvars +0x1F3 is 0
 * (not EMP'd) and the base's pvars +0x76 is 0. While that holds, the base takes no damage, however
 * big (box runs e_cw*, 2026-12-13: HP 550 through kill alls of 1e9 and more). In the game the bots'
 * EMP is what drops it; kill all puts the head into that EMP'd mark (+0x1F3 = 1) before its hit, and
 * the turret then dies through the game's own damage path (box run e_poke: base and head state 253). */
#define TURRET_HEAD_CLASS 0x20EC
#define TURRET_HEAD 0x254u
#define TURRET_SHIELDED 0x281u
#define TURRET_HEAD_EMPD 0x1F3u

static void emp_turret(gaddr m) {
    const gaddr pv = (gaddr)word_at(m + MOBY_PVARS);
    if (pv < 0x00100000u || pv >= KILL_RAM_END - 0x300u || *(uint8_t*)G(pv + TURRET_SHIELDED) == 0) {
        return;
    }
    const gaddr head = (gaddr)word_at(pv + TURRET_HEAD);
    if (head < 0x00100000u || head >= KILL_RAM_END - MOBY_SIZE) {
        return;
    }
    int16_t cls;
    memcpy(&cls, G(head + MOBY_CLASS), 2);
    const gaddr head_pv = (gaddr)word_at(head + MOBY_PVARS);
    if (cls != TURRET_HEAD_CLASS || head_pv < 0x00100000u || head_pv >= KILL_RAM_END - 0x300u
        || *(uint8_t*)G(head_pv + TURRET_HEAD_EMPD) != 0) {
        return;
    }
    *(uint8_t*)G(head_pv + TURRET_HEAD_EMPD) = 1;
    static int logged;
    if (logged < 8) {
        ++logged;
        fprintf(stderr, "[info] rac4 test menu: kill all EMPs the shielded turret 0x%08x (head 0x%08x)\n", (unsigned)m,
                (unsigned)head);
    }
}

/* One lethal hit of Ratchet's on the moby, through the game's mobyCollDamageDirect (a shielded turret
 * EMP'd first). */
static void hit_moby(gaddr m, gaddr direct) {
    emp_turret(m);
    const uint64_t ints[8] = {m, kill.in, 0, 0, 0, 0, 0, 0};
    const float floats[8] = {0};
    float result = 0.0f;
    (void)openrac_guest_call_regs(direct, ints, floats, &result, 0);
}

/* At the follow-ups' end: what is still alive of what was hit, by class (a boss in a phase that takes
 * no damage, a moby whose damage needs something else first). */
static void log_survivors(int overlay) {
    int16_t classes[16];
    int counts[16], kinds = 0, alive = 0;
    for (int i = 0; i < kill.tracked; i++) {
        if (kill.cls[i] < 0) {
            continue;
        }
        const gaddr m = kill.moby[i];
        int16_t cls;
        memcpy(&cls, G(m + MOBY_CLASS), 2);
        if ((int8_t)*(uint8_t*)G(m + MOBY_STATE) < 0 || cls != kill.cls[i]) {
            continue;
        }
        ++alive;
        int k = 0;
        while (k < kinds && classes[k] != cls) {
            ++k;
        }
        if (k == kinds && kinds < 16) {
            classes[kinds] = cls;
            counts[kinds++] = 0;
        }
        if (k < kinds) {
            ++counts[k];
        }
    }
    char text[256] = "";
    size_t n = 0;
    for (int k = 0; k < kinds && n + 24 < sizeof text; k++) {
        n += (size_t)snprintf(text + n, sizeof text - n, " %d x%d", (int)classes[k], counts[k]);
    }
    fprintf(stderr, "[info] rac4 test menu: kill all done on level %d: %d mobys hit, %d hit again, %d still alive:%s\n",
            overlay, kill.tracked, kill.rehit, alive, alive ? text : " none");
}

static void kill_step(int overlay) {
    ++refused.now;
    static int refused_level = -1;
    if (refused_level != overlay) {
        refused_level = overlay;
        refused.count = 0;
    }
    if ((kill.passes <= 0 && kill.follow_ups <= 0) || overlay < 1 || overlay > 75) {
        return;
    }
    if (overlay != kill.level) { /* the level changed under it */
        kill.passes = kill.follow_ups = 0;
        return;
    }
    const gaddr first = (gaddr)word_at(openrac_relocate_level_data(0, MOBY_FIRST_L00));
    const gaddr end = (gaddr)word_at(openrac_relocate_level_data(0, MOBY_END_L00));
    if (first == 0 || end <= first || end > KILL_RAM_END || (end - first) % MOBY_SIZE != 0) {
        fprintf(stderr, "[info] rac4 test menu: kill all: no moby list on level %d\n", overlay);
        kill.passes = kill.follow_ups = 0;
        return;
    }
    const gaddr hero = hero_moby(first, end);
    if (hero == 0) {
        fprintf(stderr, "[info] rac4 test menu: kill all: Ratchet's moby not found on level %d; nothing done\n", overlay);
        kill.passes = kill.follow_ups = 0;
        return;
    }
    if (kill.in == 0) {
        kill.in = openrac_guest_static(0x40);
    }
    uint8_t* in = (uint8_t*)G(kill.in);
    memset(in, 0, 0x40);
    /* Above any shield: a moby's TargetVars (func_L00_005EAC30) can hold a damage floor at +0x8C that a
     * hit must exceed unless the shield is down (func_L00_005F6DC0 drops it otherwise); Catacrom's shielded
     * turret base (class 10018) holds 100000.0 there until an EMP, so the old 100000 hit did nothing. */
    const float lethal = 1.0e9f;
    const uint32_t damager = hero, flags = 0x801u;
    memcpy(in + 0x10, &damager, 4);
    memcpy(in + 0x14, &flags, 4);
    memcpy(in + 0x1C, &lethal, 4);
    const gaddr direct = openrac_relocate_level_code(0, DAMAGE_DIRECT_L00);
    const gaddr ring = openrac_relocate_level_data(0, DAMAGE_RING_L00);
    int done = 0;
    if (kill.passes <= 0) {
        /* A follow-up: the mobys hit, again where they still live and their hit is gone. */
        if (kill.follow_next < 0) {
            if (--kill.follow_wait > 0) {
                return;
            }
            kill.follow_next = 0;
        }
        for (; kill.follow_next < kill.tracked && done < KILLS_PER_TICK; kill.follow_next++) {
            const int i = kill.follow_next;
            if (kill.cls[i] < 0) {
                continue;
            }
            const gaddr m = kill.moby[i];
            int16_t cls;
            memcpy(&cls, G(m + MOBY_CLASS), 2);
            if ((int8_t)*(uint8_t*)G(m + MOBY_STATE) < 0 || cls != kill.cls[i]
                || (gaddr)word_at(m + MOBY_PVARS) != kill.pvars[i]) {
                kill.cls[i] = -1; /* dead, or its place reused: never again */
                continue;
            }
            if (refusing(m)) {
                continue;
            }
            if (*(uint8_t*)G(m + MOBY_DAMAGE_SLOT) != 0xFFu && kill.hits[i] >= 2) {
                refuse(m); /* hit again a second ago and still holding the slot: it does not take hits */
                continue;
            }
            if (hit_waiting(ring, m)) {
                continue;
            }
            if (kill.hits[i] < 255) {
                ++kill.hits[i];
            }
            hit_moby(m, direct);
            ++done;
            ++kill.rehit;
        }
        if (kill.follow_next >= kill.tracked) {
            kill.follow_next = -1;
            kill.follow_wait = FOLLOW_EVERY;
            if (--kill.follow_ups <= 0) {
                log_survivors(overlay);
            }
        }
        return;
    }
    if (kill.next < first || kill.next >= end) {
        kill.next = first;
    }
    for (; kill.next < end && done < KILLS_PER_TICK; kill.next += MOBY_SIZE) {
        const gaddr m = kill.next;
        const int8_t st = (int8_t)*(uint8_t*)G(m + MOBY_STATE);
        if (st == -1) {
            kill.next = end;
            break;
        }
        if (st < 0 || m == hero || (gaddr)word_at(m + MOBY_PVARS) == 0 || hit_waiting(ring, m) || refusing(m)) {
            continue; /* dead or free, Ratchet, nothing to hit, a hit already waiting, or not taking hits */
        }
        /* His bots (class 9867) take his hits (the first Battledome check downed them), and so would
         * whatever he stands in or holds (a vehicle he rides: within a unit of him). */
        int16_t cls;
        memcpy(&cls, G(m + MOBY_CLASS), 2);
        float p[3], h[3];
        memcpy(p, G(m + 0x10u), sizeof p);
        memcpy(h, G(hero + 0x10u), sizeof h);
        const float dx = p[0] - h[0], dy = p[1] - h[1], dz = p[2] - h[2];
        if (spared(cls) || dx * dx + dy * dy + dz * dz < 1.0f) {
            continue;
        }
        if (dx * dx + dy * dy + dz * dz < 100.0f && kill.near_logged < 20) {
            ++kill.near_logged; /* what stands near him, for checking what the hit spares */
            fprintf(stderr, "[info] rac4 test menu: kill all hits moby 0x%08x class %d at %.1f units from Ratchet\n", (unsigned)m, (int)cls,
                    (double)sqrtf(dx * dx + dy * dy + dz * dz));
        }
        hit_moby(m, direct);
        track(m, cls);
        ++done;
        ++kill.hit;
    }
    if (kill.next >= end) {
        fprintf(stderr, "[info] rac4 test menu: kill all: %d mobys hit on level %d (hero moby 0x%08x, damage fn 0x%08x)\n",
                kill.hit, overlay, (unsigned)hero, (unsigned)direct);
        kill.hit = 0;
        kill.next = 0;
        if (--kill.passes <= 0) {
            kill.follow_ups = FOLLOW_UPS;
            kill.follow_wait = FOLLOW_EVERY;
            kill.follow_next = -1;
        }
    }
}

/* The bots' cover while kill all runs (its passes and follow-ups, about ten seconds): the game's hits on
 * Ratchet's combat bots (class 9867) are dropped. Kill all never hits them itself, but the enemies it
 * kills by the dozen blow up around them (the Battledome check downed both): those blasts reach the
 * bots through mobyCollDamage (func_L00_005E8490: moby, damager, flags, place, push, damage) or
 * mobyCollDamageDirect (func_L00_005E8398: moby, hit), libraries.tsv wraps here. */
static int bot_covered(int target) {
    if (kill.passes <= 0 && kill.follow_ups <= 0) {
        return 0;
    }
    const gaddr m = (gaddr)(uint32_t)target;
    if (m < 0x00100000u || m >= KILL_RAM_END - MOBY_SIZE) {
        return 0;
    }
    int16_t cls;
    memcpy(&cls, G(m + MOBY_CLASS), 2);
    if (cls != 9867) {
        return 0;
    }
    static int logged;
    if (logged < 4) {
        ++logged;
        fprintf(stderr, "[info] rac4 test menu: kill all kept a hit off Ratchet's bot 0x%08x\n", (unsigned)m);
    }
    return 1;
}

float func_L00_005E8490__game(int a0, int a1, int a2, int a3, int a4, float a5);
int func_L00_005E8398__game(int a0, int a1);

float func_L00_005E8490(int a0, int a1, int a2, int a3, int a4, float a5) {
    if (bot_covered(openrac_guest_quad_pending ? (int)openrac_guest_quad_args[0] : a0)) {
        openrac_guest_quad_pending = 0;
        openrac_guest_hi_pending = 0;
        openrac_guest_quad_result[0] = openrac_guest_quad_result[1] = 0;
        return 0.0f;
    }
    return func_L00_005E8490__game(a0, a1, a2, a3, a4, a5);
}

int func_L00_005E8398(int a0, int a1) {
    if (bot_covered(a0)) {
        openrac_guest_quad_pending = 0;
        openrac_guest_hi_pending = 0;
        return 0;
    }
    return func_L00_005E8398__game(a0, a1);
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
    /* From the hero's place in the player block (program.c's hero(): 8 0x22CD20, 11 0x22CDA0, 13 0x22D020,
     * 14 0x22CEE0) + 0x13BAA0, as level 1's 0x2302E0 -> 0x36BD80. Shaar's health is 0x35C0 lower, not
     * as far as its place (0x3600 lower): 10 of 10 at 0x3687C0 in a level 6 dump, 1.0 at the old 0x368950. */
    case 6: return HEALTH_L1 - 0x35C0u;
    case 8: return 0x0022CD20u + 0x13BAA0u;
    case 11: return 0x0022CDA0u + 0x13BAA0u;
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

/* OPENRAC_RESULT_FILE=<path>: written once when a challenge is won (outcome word 1) and the results
 * screen shows (mode 4); never on CHALLENGE FAILED (outcome 2). */
static void result_file(int overlay) {
    static int done = 0, logged = 0;
    static long ticks = 0;
    ++ticks;
    const char* path = openrac_env_string("OPENRAC_RESULT_FILE");
    if (done || path == NULL || path[0] == '\0' || overlay < 1 || overlay > 75) {
        return;
    }
    const gaddr outcome_at = openrac_relocate_level_data(1, OUTCOME_WORD_L1);
    const int32_t outcome = word_at(outcome_at), mode = word_at(RESULTS_MODE);
    if (!logged) {
        logged = 1;
        fprintf(stderr, "[info] rac4 test menu: OPENRAC_RESULT_FILE watches outcome 0x%08x on level %d\n",
                (unsigned)outcome_at, overlay);
    }
    if (outcome != 1 || mode != 4) {
        return;
    }
    done = 1;
    const int32_t index = word_at(openrac_relocate_level_data(1, INDEX_WORD_L1));
    char when[32] = "";
    const time_t now = time(NULL);
    strftime(when, sizeof when, "%Y-%m-%dT%H:%M:%S", localtime(&now));
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        fprintf(stderr, "[info] rac4 test menu: cannot write OPENRAC_RESULT_FILE %s\n", path);
        return;
    }
    fprintf(f, "{\"result\": \"won\", \"level\": %d, \"challenge_index\": %d, \"tick\": %ld, \"time\": \"%s\"}\n",
            overlay, (int)index, ticks, when);
    fclose(f);
    fprintf(stderr, "[info] rac4 test menu: challenge won (level %d, index %d): wrote %s\n", overlay, (int)index, path);
}

/* 1 while a pick is on its way: over the front end, a pick waiting for the loaded save, or the pick's
 * level not in for long yet (the test menu's fast load runs until then). */
static int loading(void) {
    if (openrac_game_loaded_overlay() == OPENRAC_OVERLAY_EXE || after_load.place >= 0) {
        return 1;
    }
    return pending.level > 0 && pending.in_level < 300;
}

/* OPENRAC_TEST_MENU_EASY=1: the difficulty (D_0021DF64, the game's own; D_0021DD28 its level copy,
 * func_L01_00584038) held at Couch Potato, 0 (the "lower the difficulty?" prompt counts it down). */
#define DIFFICULTY 0x0021DF64u
#define DIFFICULTY_LEVEL 0x0021DD28u

static void couch_potato(void) {
    static int on = -1;
    if (on < 0) {
        const char* v = openrac_env_string("OPENRAC_TEST_MENU_EASY");
        on = v != NULL && v[0] != '\0' && v[0] != '0';
        if (on) {
            fprintf(stderr, "[info] rac4 test menu: difficulty held at Couch Potato\n");
        }
    }
    if (on) {
        const int32_t zero = 0;
        memcpy(G(DIFFICULTY), &zero, 4);
        memcpy(G(DIFFICULTY_LEVEL), &zero, 4);
    }
}

static void tick(int god, int ammo) {
    const int overlay = openrac_game_loaded_overlay();
    couch_potato();
    hold_index(overlay);
    result_file(overlay);
    rac4_test_menu_front_end_probe();
    if (pending.level > 0) {
        ++pending.ticks;
        if (overlay == pending.level) {
            ++pending.in_level;
        }
        uint8_t* block = block_of(pending.level);
        /* The picked record's bit 2 (active); the station's tournament records are in its block too. */
        /* Running: the level's index word is the pick's and its record active (bit 2). The index word
         * too: a finished save's records can be active already (the Control Level's ran "at once"). */
        int32_t index_now;
        memcpy(&index_now, G(openrac_relocate_level_data(1, INDEX_WORD_L1)), 4);
        const int running = overlay == pending.level && index_now == pending.record
                            && (block[pending.record * RECORD + 8] & 4) != 0;
        if (overlay == pending.level && pending.in_level == 600) {
            /* The verdict the launchers' sweep reads: did the pick start, or does the level wait at a
             * menu (index word not the pick's, or its record not active)? */
            fprintf(stderr, "[info] rac4 test menu: check level %d: index word %d (wanted %d), record status 0x%02x -> %s\n",
                    pending.level, (int)index_now, pending.record, block[pending.record * RECORD + 8],
                    running ? "STARTED" : "NOT STARTED");
        }
        /* Some challenges (Kronos's Introducing Shellshock) wait at a briefing for Cross before their
         * record turns active: after 2400 ticks on the level the others are listed anyway. Kept until
         * the verdict (600 ticks in). */
        if ((running && pending.in_level > 600) || pending.in_level > 2400 || pending.ticks > 20000) {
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
    kill_step(overlay);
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
    .loading = loading,
    .planet_select_row = planet_select_row,
    .kill_all = kill_all,
    .tick = tick,
};

/* From rac4_install_front_end (program.c). */
void rac4_test_menu_install(void) {
    const char* v = openrac_env_string("OPENRAC_TEST_MENU");
    const char* kill_env = openrac_env_string("OPENRAC_TEST_KILL_ALL");
    const char* result_env = openrac_env_string("OPENRAC_RESULT_FILE");
    if ((v != NULL && v[0] == '1') || (kill_env != NULL && kill_env[0] != '\0')
        || (result_env != NULL && result_env[0] != '\0')) {
        openrac_game_test_menu = &game;
        fprintf(stderr, "[info] rac4 test menu: on (press L or Select+R1 in game)\n");
    }
}
