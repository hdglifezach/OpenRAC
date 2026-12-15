/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (c) 2026 the OpenRAC contributors
 *
 * Ratchet: Deadlocked (NTSC-U): native level renderers (modeled on rac3-pal/host/render.c),
 * plus tail-jump thunk wrappers whose 8-byte MIPS `j <target>; nop` bodies do not expose
 * their target's argument registers to hostgen's signature pass.
 */
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "game_protos.h"
#include "openrac/frame.h"
#include "openrac/game_host.h"
#include "openrac/guest.h"

/* Level 0's globals, relocated to whichever level is currently loaded. */
#define L00(a) OPENRAC_LDATA(0, (gaddr)(a))

/* Level 0's addresses (verified from 00_multiplayer_menu.elf):
 * - list_pointer: DrawTfrag (0x0066E638 + 0x88) reads 0x00222EE0
 * - camera_rows: BuildViewMatrices (0x005ABAA8 + 0x14/0x30) uses 0x0022C9E0 (eye -0x20, view -0x160)
 * - view_context: BuildViewMatrices/UpdateFog uses 0x0023C640 (+0xB0/+0xB4 tan half-FOV)
 * - moby_max_distance: MobyProc (0x005E4618 + 0x170) lw $s7, -13543($gp) = 0x00222498
 * - moby_groups: MobyProc (0x005E4618 + 0xBC) copies 0x0023FC80 to SPR+0x3800
 * - sky_matrix: 0x0066A378 writes 4x4 matrix to 0x0032ACE0 before calling SkyDrawShell 0x00669BC8
 */
#define LIST_POINTER      0x00222EE0u
#define CAMERA_ROWS       0x0022C9E0u
#define VIEW_CONTEXT      0x0023C640u
#define MOBY_MAX_DISTANCE 0x00222498u
#define MOBY_GROUPS       0x0023FC80u
#define SKY_MATRIX        0x0032ACE0u

static void anchor_levels(void) {
    const gaddr ptr = L00(LIST_POINTER);
    if (ptr == 0 || ptr >= 0x02000000u) {
        openrac_frame_anchor(0);
        return;
    }
    const gaddr at = GREF(gaddr, ptr);
    openrac_frame_anchor(at < 0x02000000u ? at : 0);
}

/* DrawTfrag (L00:0x0066E638): terrain pass and world anchor in the display list. */
int func_L00_0066E638(void) {
    openrac_game_draw(OPENRAC_DRAW_TERRAIN);
    anchor_levels();
    openrac_frame_world(OPENRAC_DRAW_TERRAIN);
    return 0;
}

/* DrawTies (L00:0x006703A0). */
void func_L00_006703A0(void) {
    openrac_game_draw(OPENRAC_DRAW_TIES);
}

/* DrawShrubs (L00:0x00666EF8). */
void func_L00_00666EF8(void) {
    openrac_game_draw(OPENRAC_DRAW_SHRUBS);
}

/* SkyDrawShell (L00:0x00669BC8). */
int func_L00_00669BC8(int shell) {
    openrac_game_world_view();
    const gaddr mat = L00(SKY_MATRIX);
    float m[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f,
    };
    if (mat != 0 && mat + sizeof(m) <= 0x02000000u) {
        memcpy(m, G(mat), sizeof(m));
    }
    openrac_game_sky_shell(shell, m);
    openrac_game_draw(OPENRAC_DRAW_SKY);
    return 0;
}

/* MobyProc's drawn flag (+0x31), matching Deadlocked's MobyProc (0x005E4618):
 * occlusion bytes are at +0x2E (mask) and +0x2F (group index), modeBits at +0x34,
 * alpha at +0x23, drawDist at +0x32, state at +0x20. */
static void mark_drawn_mobys_at(gaddr first, int count, gaddr cam_rows, gaddr view_ctx,
                                gaddr max_dist_addr, gaddr groups_addr) {
    if (first == 0 || first >= 0x02000000u) {
        return;
    }
    if (cam_rows < 0x160u || cam_rows >= 0x02000000u || view_ctx == 0 || view_ctx >= 0x02000000u
        || max_dist_addr == 0 || max_dist_addr >= 0x02000000u
        || groups_addr == 0 || groups_addr + 0x80u > 0x02000000u) {
        return;
    }

    float eye[3], block[12], rows[12], tx, ty;
    memcpy(eye, G(cam_rows - 0x20u), sizeof(eye));
    memcpy(block, G(cam_rows - 0x160u), sizeof(block));
    for (int c = 0; c < 3; ++c) {
        rows[c] = block[c * 4 + 2];
        rows[4 + c] = -block[c * 4 + 0];
        rows[8 + c] = -block[c * 4 + 1];
    }
    memcpy(&tx, G(view_ctx + 0xB0u), 4);
    memcpy(&ty, G(view_ctx + 0xB4u), 4);
    if (!(tx > 0.05f && tx < 10.0f)) {
        tx = 0.63f;
    }
    if (!(ty > 0.05f && ty < 10.0f)) {
        ty = tx * 0.756f;
    }
    const float kx = sqrtf(1.0f + tx * tx);
    const float ky = sqrtf(1.0f + ty * ty);
    const gaddr end = first + (gaddr)count * 0x100u;
    const int max_distance = GREF(int, max_dist_addr);
    const uint8_t* groups = G(groups_addr);

    for (gaddr m = first; (count < 0 || m != end) && m - first < 0x100u * 4096u; m += 0x100u) {
        if (m + 0x100u > 0x02000000u) {
            break;
        }
        uint8_t* b = G(m);
        const int8_t state = (int8_t)b[0x20];
        if (state == -1) {
            break;
        }
        if (state < 0) {
            continue;
        }
        const uint8_t grp = b[0x2F];
        int drawn = (grp < 0x80u && (b[0x2E] & groups[grp]) != 0)
                    && (*(uint16_t*)(b + 0x34) & 0x81) == 0 && b[0x23] >= 8;
        if (drawn) {
            float sphere[4];
            memcpy(sphere, b, sizeof(sphere));
            const float r = sphere[3] / 1024.0f;
            const float d[3] = {
                sphere[0] / 1024.0f - eye[0],
                sphere[1] / 1024.0f - eye[1],
                sphere[2] / 1024.0f - eye[2],
            };
            int distance = *(int16_t*)(b + 0x32);
            if (max_distance > 0 && distance > max_distance) {
                distance = max_distance;
            }
            const float z = d[0] * rows[0] + d[1] * rows[1] + d[2] * rows[2];
            const float x = d[0] * rows[4] + d[1] * rows[5] + d[2] * rows[6];
            const float y = d[0] * rows[8] + d[1] * rows[9] + d[2] * rows[10];
            drawn = z <= (float)distance && z + r > 32.0f / 1024.0f
                    && fabsf(x) - r * kx <= tx * z && fabsf(y) - r * ky <= ty * z;
        }
        b[0x31] = (uint8_t)(drawn ? 1 : 0);
    }
}

static void mark_drawn_mobys(gaddr first, int count) {
    mark_drawn_mobys_at(first, count, L00(CAMERA_ROWS), L00(VIEW_CONTEXT), L00(MOBY_MAX_DISTANCE),
                        L00(MOBY_GROUPS));
}

/* MobyProc (L00:0x005E4618): returns unchanged job list end `a1` (stored by func_L00_005DEB48). */
int func_L00_005E4618(int a0, int a1, int a2, int a3) {
    (void)a3;
    mark_drawn_mobys((gaddr)a0, a2);
    anchor_levels();
    if (a2 < 0) {
        openrac_frame_world_mobys();
    }
    openrac_game_draw(OPENRAC_DRAW_MOBYS);
    openrac_frame_mobys((gaddr)a0, a2);
    return a1;
}

/* 8-byte MIPS tail-jump thunks (`j <target>; nop`) whose 1-argument signature is hidden from
 * hostgen's instruction scan because the thunk never touches $a0 itself. */
int func_L00_00520F68(unsigned int a0) {
    return func_L00_004FAD28((gaddr)a0);
}

int func_L00_005E4298(int a0) {
    return func_L00_005E1090(a0);
}

int func_L01_0058E0D8(int a0) {
    return func_L00_005E1090(a0);
}

/* DrawFrame's per-frame scratchpad vertex lighting and GIF texture-packet patching passes
 * (1:1 equivalents of rac3-pal/host/render.c's TfragLighting/TfragGifs/TieColours/TieGifs/
 * ShrubLighting/ShrubGifs/MobyGifs): the extracted level carries its own vertex lighting
 * and textures, and the native renderers do not build console GIF/VU1 packets. */
int func_L00_0066F768(int a0) {
    (void)a0;
    return 0;
}

int func_L00_0066E598(void) {
    return 0;
}

int func_L00_00674160(void) {
    return 0;
}

void func_L00_006702E0(void) {}

int func_L00_00668B80(int a0) {
    (void)a0;
    return 0;
}

void func_L00_00666DF0(void) {}

int func_L00_005DE2A8(void) {
    return 0;
}

/* PartProc (L00:0x00607BF0, hand-written; the boot program's copy is 0x00490C50), rac3's
 * func_L01_00461CB8 with Deadlocked's addresses: it streams the pool ($gp-relative word 0x00222558,
 * 0x40-byte records, byte 1 bit 7 a free one) to the scratchpad 32 records at a time up to the
 * highest slot in use (0x00222560), and builds VU1 particle packets, which the port does not run:
 * every sprite, spark, smoke puff and explosion fireball went nowhere. Each live record goes to the
 * window instead, as rac3's. Its texture is the 8-byte entry at record byte 2 of the table PartProc
 * sends to scratchpad 0x3000 (0x002760C0, `ld $t0, 0x3000($t1)`), as rac3's: the high half the
 * pixels' address << 4 with the log2 of the side, the low half the palette's address << 4 with,
 * unlike rac3's, the palette's CPSM in the low nibble (its uploader 0x00608818 puts it in TEX0 bit
 * 51 and sends 0x400 - CPSM * 0x100 bytes). Unlike rac3's, the pixels are kept as the PSMCT32
 * rectangle the uploader sends (half the side each way), so read linearly they came out as stripes. */
#define PARTICLE_POOL     0x00222558u
#define PARTICLE_HIGHEST  0x00222560u
#define PARTICLE_TEXTURES 0x002760C0u

int func_L00_00607BF0(void) {
    const gaddr pool = GREF(gaddr, L00(PARTICLE_POOL));
    const int highest = GREF(int, L00(PARTICLE_HIGHEST));
    const gaddr table = L00(PARTICLE_TEXTURES);
    if (pool == 0 || pool >= 0x01FE0000u) {
        return 0;
    }
    for (int i = 0; i <= highest && i < 2048; ++i) {
        const gaddr at = pool + (gaddr)i * 0x40;
        const uint8_t* r = G(at);
        if ((r[1] & 0x80) != 0) {
            continue;
        }
        uint64_t entry;
        memcpy(&entry, G(table + (gaddr)r[2] * 8), 8);
        openrac_game_particle_psm(
            r,
            (uint32_t)(entry >> 32) >> 4,
            (uint32_t)entry >> 4,
            (int)(entry & 0xF) | OPENRAC_PARTICLE_CT32_PIXELS,
            (int)((entry >> 32) & 0xF),
            0x80000000u | ((at >> 6) & 0x7FFFFu) << 8 | r[0]
        );
    }
    return 0;
}

/* The levels' world quad (func_L00_005B59E0, the boot program's func_0044DB58: a0 the list, a1 a quad
 * record as rac3's DrawWorldQuad takes: four corners (+0x00), four RGBA words (+0x40), four ST pairs
 * (+0x50), then CLAMP_1, TEX0_1, TEX1_1 and ALPHA_1 (+0x70..+0x88); a2, when set, a matrix the
 * corners go through first) appends its corners for a VU1 program, which the port does not run.
 * The flight between planets draws the destination this way: the planet's update (the levels' copy
 * of func_004F5E48, level 0's 0x00688010) faces a quad to the camera, textured with the picture the
 * flight's state holds (level 0's 0x00335FF8: +0 the picture, +8 the TEX0 func_004F3440 took for it;
 * a picture starts with the word 0x50494632, its CLUT at +0x20 and its 8-bit pixels at +0x420).
 * That quad is drawn natively from the picture, as rac3-pal's flight planet; any other goes the
 * game's way. */
#define FLIGHT_STATE 0x00335FF8u
#define PICTURE_MAGIC 0x50494632u /* a picture's first word, as the game checks it */

void func_L00_005B59E0__game(int a0, int a1, int a2, int a3);

static int flight_planet_quad(gaddr record, gaddr matrix) {
    const gaddr state = L00(FLIGHT_STATE);
    if (record == 0 || state == 0 || state + 0x10u > 0x02000000u) {
        return 0;
    }
    openrac_game_quad q;
    memset(&q, 0, sizeof(q));
    memcpy(&q.tex0, G(record + 0x78u), 8);
    const gaddr picture = GREF(gaddr, state);
    if (q.tex0 == 0 || GREF(uint64_t, state + 8u) != q.tex0 || picture < 0x00100000u
        || picture + 0x420u > 0x02000000u || GREF(uint32_t, picture) != PICTURE_MAGIC
        || ((q.tex0 >> 20) & 0x3Fu) != 0x13u) {
        return 0;
    }
    const uint32_t width = 1u << ((q.tex0 >> 26) & 0xFu), height = 1u << ((q.tex0 >> 30) & 0xFu);
    if (picture + 0x420u + width * height > 0x02000000u) {
        return 0;
    }
    memcpy(q.corner, G(record), sizeof(q.corner));
    if (matrix != 0) {
        float m[16];
        memcpy(m, G(matrix), sizeof(m));
        for (int k = 0; k < 4; ++k) {
            const float x = q.corner[k][0], y = q.corner[k][1], z = q.corner[k][2],
                        w = q.corner[k][3];
            for (int i = 0; i < 4; ++i) {
                q.corner[k][i] = x * m[i] + y * m[4 + i] + z * m[8 + i] + w * m[12 + i];
            }
        }
    }
    memcpy(q.rgba, G(record + 0x40u), sizeof(q.rgba));
    memcpy(q.st, G(record + 0x50u), sizeof(q.st));
    memcpy(&q.clamp, G(record + 0x70u), 8);
    memcpy(&q.tex1, G(record + 0x80u), 8);
    memcpy(&q.alpha, G(record + 0x88u), 8);
    q.clut = picture + 0x20u;
    q.pixels = picture + 0x420u;
    q.source = 1;
    q.id = 0x10000000u | ((state >> 4) & 0x0FFFFFFFu);
    openrac_game_effect_quad(&q);
    return 1;
}

void func_L00_005B59E0(int a0, int a1, int a2, int a3) {
    if (!flight_planet_quad((gaddr)a1, (gaddr)a2)) {
        func_L00_005B59E0__game(a0, a1, a2, a3);
    }
}

/* The loading screen between levels (the flight to Dreadzone Station after a New Game): the boot
 * program's func_004F5C80 runs once a frame while it shows, and nowhere else (PCSX2: 60 calls a
 * second over the flight, none in Boot Camp). Its mobys (the planet 7683 and the ship 10086 of
 * loading pack 1, at 0x00962580 in retail) are drawn by the boot program's own MobyProc,
 * func_00470BF0, with the boot program's globals: the level copy's camera rows 0x0022C9E0, view
 * context 0x0023C640 and moby groups 0x0023FC80 are 0x00229BE0, 0x00237240 and 0x0023A880 there
 * (its instructions against level 0's copy); the draw distance word is $gp's, the same. */
#define BOOT_CAMERA_ROWS  0x00229BE0u
#define BOOT_VIEW_CONTEXT 0x00237240u
#define BOOT_MOBY_GROUPS  0x0023A880u
#define BOOT_LIST_POINTER 0x00221E20u
#define BOOT_SKY_HEADER   0x00221CF0u
#define BOOT_SKY_MATRIX   0x00323280u

int func_004F5C80__game(int a0);
int func_00470BF0__game(int a0, int a1, int a2, int a3);
void func_004DF098__game(int a0);

static unsigned g_frame = 1;
static unsigned g_loading_frame = 0;

/* The Game Settings page's 16:9 (WIDESCREEN) byte (the boot program's data, read at +0x1DEB of
 * 0x00170000 wherever the game frames its view) is the picture's shape. On, the game narrows its
 * vertical view for a television that stretches the picture to 16:9, as Going Commando's does
 * (rac2/host/cutscene_wide.c): the port's world fills the width with the game's horizontal view
 * rather than widening it again, which stretched the world, while the game's 2D keeps the 4:3
 * picture's shape (it is not drawn squeezed for the television's stretch). Off, the picture is the
 * game's 4:3, with side bars in a wider window. */
#define GAME_WIDESCREEN 0x00171DEBu

static void count_frames(unsigned frame) {
    g_frame = frame + 1;
    /* The player's choice is the port's (game_widescreen, 16:9 by default), not the save card's:
     * the byte taking another value at boot or in the frames after a card read (a save's settings
     * arriving, made before or by another player) is put back; any other change is the player's
     * own, in Game Settings, and kept. */
    static int widescreen_seen = -1;
    static uint32_t card_reads_seen;
    static unsigned card_read_until;
    const uint32_t reads = openrac_game_card_reads();
    if (reads != card_reads_seen) {
        card_reads_seen = reads;
        card_read_until = frame + 180;
    }
    const int byte = GREF(uint8_t, GAME_WIDESCREEN) != 0;
    if (byte != widescreen_seen) {
        if (widescreen_seen < 0 || frame <= card_read_until) {
            GREF(uint8_t, GAME_WIDESCREEN) = (uint8_t)openrac_game_widescreen_setting();
        } else {
            openrac_game_set_widescreen_setting(byte);
        }
        widescreen_seen = GREF(uint8_t, GAME_WIDESCREEN) != 0;
    }
    const int wide = GREF(uint8_t, GAME_WIDESCREEN) != 0;
    openrac_game_picture_4_3(!wide);
    if (wide) {
        openrac_game_full_width_world_view();
    }
}

void rac4_loading_install(void) {
    openrac_game_on_frame = count_frames;
}

/* Whether the loading screen showed this frame or the last. */
int rac4_loading_active(void) {
    return g_loading_frame != 0 && g_frame - g_loading_frame <= 1;
}

int func_004F5C80(int a0) {
    g_loading_frame = g_frame;
    return func_004F5C80__game(a0);
}

/* The boot program's SkyDrawShell (0x004DF098, counterpart of levels' func_L00_00669BC8 and
 * rac3-pal's func_003CE798): over the loading screen, the sky shells (stars and nebula, built into
 * BOOT_SKY_MATRIX by func_004DEBA0) are drawn natively from level 97's exported sky.glb so the
 * starfield spans the full widescreen view instead of going out as 4:3-narrowed GS packets behind
 * the widescreen ship. */
void func_004DF098(int shell) {
    if (!rac4_loading_active()) {
        func_004DF098__game(shell);
        return;
    }
    const gaddr hdr = GREF(gaddr, BOOT_SKY_HEADER);
    if (hdr == 0 || hdr + 8u > 0x02000000u || shell < 0 || shell >= GREF(int16_t, hdr + 6u)) {
        return;
    }
    openrac_game_world_view();
    float m[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f,
    };
    memcpy(m, G(BOOT_SKY_MATRIX), sizeof(m));
    openrac_game_sky_shell(shell, m);
    openrac_game_draw(OPENRAC_DRAW_SKY);
}

/* The boot program's MobyProc: over the loading screen, the mobys are the loading world's (level
 * 97, extracted from the pack) and drawn natively, as the levels' copy draws theirs; elsewhere the
 * game's own. */
int func_00470BF0(int a0, int a1, int a2, int a3) {
    if (!rac4_loading_active()) {
        return func_00470BF0__game(a0, a1, a2, a3);
    }
    mark_drawn_mobys_at((gaddr)a0, a2, BOOT_CAMERA_ROWS, BOOT_VIEW_CONTEXT, MOBY_MAX_DISTANCE,
                        BOOT_MOBY_GROUPS);
    /* Its list ends at a moby whose state is -1 (a2 is -1: "to the end"); no level list holds it
     * for openrac_frame_world_mobys, so the mobys go to the frame by their count. */
    int count = a2;
    if (count < 0 && a0 != 0 && (gaddr)a0 < 0x02000000u) {
        count = 0;
        while ((gaddr)a0 + 0x100u * (gaddr)(count + 1) <= 0x02000000u && count < 4096
               && (int8_t)GREF(uint8_t, (gaddr)a0 + 0x100u * (gaddr)count + 0x20u) != -1) {
            ++count;
        }
    }
    /* Split the loading screen's 2D display list here (like rac3-pal's func_003CB6B8): the clear
     * stays under the loading world while the destination planet name text drawn afterwards stays
     * on top of the native sky and ship. */
    openrac_game_world_view();
    openrac_frame_anchor_at(BOOT_LIST_POINTER);
    openrac_frame_world(OPENRAC_DRAW_MOBYS);
    openrac_game_draw(OPENRAC_DRAW_MOBYS);
    openrac_frame_mobys((gaddr)a0, count);
    return a1;
}
