/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (c) 2026 the OpenRAC contributors
 *
 * Deadlocked's movie player entry (func_004EEEB0, and levels' wrapper func_L00_00680FA8).
 * The native player decodes each MPEG-2 / ADPCM stream and invokes movie_overlay per blank
 * so EE 2D overlays (title loop "Press the START button" via func_004496E0, opening title
 * card and subtitles via func_00449840) are drawn over the decoded frame through the
 * active 2D DMA display list just like Up Your Arsenal (rac3-pal/host/movie.c).
 */
#include <stdint.h>

#include "openrac/game_host.h"
#include "openrac/guest.h"

int func_00139DA0(unsigned int channel, unsigned int chain);
void func_004496E0(void);
int func_00449840(void);

#define MOVIE_PICTURE 0x52344D31u
#define MOVIE_BACKDROP 0x52344D32u
#define BACKDROP_SHRINK 8
#define BACKDROP_WIDTH (512 / BACKDROP_SHRINK)
#define BACKDROP_HEIGHT (448 / BACKDROP_SHRINK)
#define BACKDROP_LIGHT 224

static uint8_t s_backdrop[BACKDROP_WIDTH * BACKDROP_HEIGHT * 4];
static uint32_t s_gs_allocator;
static int s_level_flip;

static gaddr movie_list_buffers(int* is_exe) {
    if (openrac_game_loaded_overlay() == OPENRAC_OVERLAY_EXE) {
        if (is_exe) {
            *is_exe = 1;
        }
        return 0x00221E18u;
    }
    if (is_exe) {
        *is_exe = 0;
    }
    return OPENRAC_LDATA(0, 0x00222ED8u);
}

/* Blurred, darkened 1/8th-scale backdrop for widescreen sidebars around 4:3 FMVs. */
static int make_backdrop(const uint8_t* from, int lines) {
    static int sums[BACKDROP_HEIGHT][BACKDROP_WIDTH][3];
    static int pass[BACKDROP_HEIGHT][BACKDROP_WIDTH][3];
    const int rows = (lines + BACKDROP_SHRINK - 1) / BACKDROP_SHRINK;
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < BACKDROP_WIDTH; ++x) {
            int c[3] = {0, 0, 0}, n = 0;
            for (int py = y * BACKDROP_SHRINK; py < (y + 1) * BACKDROP_SHRINK && py < lines; ++py) {
                const uint8_t* p = from + ((size_t)py * 512u + (size_t)x * BACKDROP_SHRINK) * 4u;
                for (int px = 0; px < BACKDROP_SHRINK; ++px, p += 4, ++n) {
                    c[0] += p[0];
                    c[1] += p[1];
                    c[2] += p[2];
                }
            }
            for (int k = 0; k < 3; ++k) {
                sums[y][x][k] = n > 0 ? c[k] / n : 0;
            }
        }
    }
    for (int round = 0; round < 3; ++round) {
        for (int y = 0; y < rows; ++y) {
            for (int x = 0; x < BACKDROP_WIDTH; ++x) {
                const int l = x > 0 ? x - 1 : x;
                const int r = x + 1 < BACKDROP_WIDTH ? x + 1 : x;
                for (int k = 0; k < 3; ++k) {
                    pass[y][x][k] = (sums[y][l][k] + sums[y][x][k] * 2 + sums[y][r][k]) / 4;
                }
            }
        }
        for (int y = 0; y < rows; ++y) {
            const int u = y > 0 ? y - 1 : y;
            const int d = y + 1 < rows ? y + 1 : y;
            for (int x = 0; x < BACKDROP_WIDTH; ++x) {
                for (int k = 0; k < 3; ++k) {
                    sums[y][x][k] = (pass[u][x][k] + pass[y][x][k] * 2 + pass[d][x][k]) / 4;
                }
            }
        }
    }
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < BACKDROP_WIDTH; ++x) {
            uint8_t* p = s_backdrop + ((size_t)y * BACKDROP_WIDTH + (size_t)x) * 4u;
            for (int k = 0; k < 3; ++k) {
                p[k] = (uint8_t)(sums[y][x][k] * BACKDROP_LIGHT / 256);
            }
            p[3] = 0x80;
        }
    }
    return rows;
}

static void record_frame(gaddr cursor, const uint8_t* rgba, int width, int height) {
    openrac_frame_anchor(GREF(gaddr, cursor));
    if (width == 512 && openrac_game_picture_wider() > 1.001f) {
        const int rows = make_backdrop(rgba, height < 448 ? height : 448);
        openrac_frame_picture_set(MOVIE_BACKDROP, s_backdrop, BACKDROP_WIDTH, rows);
        openrac_frame_picture(
            MOVIE_BACKDROP, NULL, 0x80808080u, OPENRAC_BLEND_OPAQUE | OPENRAC_PICTURE_WHOLE
        );
    }
    openrac_frame_picture_set(MOVIE_PICTURE, rgba, width, height);
    openrac_frame_picture(MOVIE_PICTURE, NULL, 0x80808080u, OPENRAC_BLEND_OPAQUE);
}

static void movie_overlay(const uint8_t* rgba, int width, int height) {
    if (width <= 0 || height <= 0 || width > 1024 || height > 1024) {
        return;
    }
    int is_exe = 0;
    const gaddr bufs = movie_list_buffers(&is_exe);
    if (bufs == 0 || bufs + 8u > 0x02000000u) {
        return;
    }
    const int idx = is_exe ? (GREF(int32_t, 0x00221E2Cu) & 1) : s_level_flip;
    const gaddr list = GREF(gaddr, bufs + 4u * (uint32_t)idx);
    if (list == 0 || list + 64u > 0x02000000u) {
        return;
    }

    const gaddr cursor = 0x00221E20u;
    const gaddr kept = GREF(gaddr, cursor);
    gaddr p = list;

    /* Same 2D GS setup REF tags as func_00488A98 before drawing text. */
    const gaddr gs_env = GREF(gaddr, 0x0021DA7Cu);
    if (gs_env != 0 && gs_env + 0xC0u < 0x02000000u) {
        GREF(uint32_t, p + 0) = 0x30000009u;
        GREF(uint32_t, p + 4) = (gs_env + 0xC0u) & 0x0FFFFFFFu;
        GREF(uint32_t, p + 8) = 0u;
        GREF(uint32_t, p + 12) = 0x50000009u;
        p += 16u;
    }
    GREF(uint32_t, p + 0) = 0x30000025u;
    GREF(uint32_t, p + 4) = 0x0020C1A0u;
    GREF(uint32_t, p + 8) = 0u;
    GREF(uint32_t, p + 12) = 0x50000025u;
    p += 16u;

    GREF(gaddr, cursor) = p;
    record_frame(cursor, rgba, width, height);

    /* Re-anchor GS font VRAM and force func_00454060 to upload font pages for this blank,
     * since the normal loop (and its frame counter D_002211CC) does not advance during FMVs. */
    GREF(uint32_t, 0x0021DA30u) = s_gs_allocator;
    GREF(int32_t, 0x0021ECDCu) = 1;

    /* Retail increments D_00237074 at 60 Hz blanks; native overlay fires per ~30 fps video frame. */
    GREF(int32_t, 0x00237074u) += 2;
    if (GREF(int32_t, 0x0023A800u) != 0) {
        func_004496E0();
    } else {
        func_00449840();
    }

    const gaddr end = GREF(gaddr, cursor);
    GREF(uint32_t, end + 0) = 0x70000000u; /* END */
    GREF(uint32_t, end + 4) = 0u;
    GREF(uint64_t, end + 8) = 0u;
    GREF(gaddr, cursor) = kept;

    if (is_exe) {
        GREF(int32_t, 0x00221E2Cu) = idx ^ 1;
    } else {
        s_level_flip ^= 1;
    }
    func_00139DA0(0x10009000u, list & 0x0FFFFFFFu);
}

int func_004EEEB0(int sector, int bytes, int allocator, int channel, int display_mode) {
    (void)allocator;
    (void)display_mode;
    s_level_flip = 0;
    s_gs_allocator = GREF(uint32_t, 0x0021DA30u);
    const int ret = openrac_game_play_movie_over(
        (uint32_t)sector, (uint32_t)bytes, channel, 1, movie_overlay
    );
    GREF(uint32_t, 0x0021DA30u) = s_gs_allocator;
    GREF(int32_t, 0x0021DAD8u) &= ~0x80;
    return ret;
}

/* The levels' copy (catalogue row "main", level 0's place first). */
int func_L00_00680FA8(int sector, int bytes, int allocator, int channel, int display_mode) {
    return func_004EEEB0(sector, bytes, allocator, channel, display_mode);
}
