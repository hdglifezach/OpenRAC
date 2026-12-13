/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (c) 2026 the OpenRAC contributors
 *
 * Ratchet: Deadlocked's full-screen pictures, drawn natively through the frame recorder (modeled on
 * rac3-pal/host/picture.c). func_004E7E58 (main.elf) and func_L00_00679840 (levels) upload a 32-bit
 * RGBA picture from EE memory in 512x32 PSMCT32 strips and return its TEX0:
 * - Main menu (func_00437EB0): 512x416 Dreadzone stadium artwork into the active draw buffer
 *   (*(0x001DFCF4) = 0x001E8000, FBP 0xF4, block 0x1E80).
 * - Loading screen (func_004F5700 / func_L00_006878C8): 512x512 artwork into *(0x001DFCF4).
 * - Off-screen texture uploads (e.g. func_0054C8B0 -> 0x00300000): write to texture VRAM and are
 *   later sampled by textured sprites, so they fall through to the game's GS transfers.
 *
 * In a picture wider than 4:3, the artwork is cover-cropped uniformly across the whole wide target
 * so full-screen backdrops (main menu stadium, loading art) fill 16:9 seamlessly without either a
 * 4:3 centre box or horizontal stretching. */
#include <stdint.h>

#include "openrac/frame.h"
#include "openrac/game_host.h"
#include "openrac/guest.h"

int func_004E7E58__game(int pixels, int frame, int width, int height);
int func_L00_00679840__game(int pixels, int frame, int width, int height);

/* The active draw buffer's GS byte address (0x001E8000 on NTSC-U, FBP 0xF4, block 0x1E80). */
#define DRAW_BUFFER_ADDR 0x001DFCF4u
/* Display list write cursor: main.elf and level 0's relocated copy. */
#define MAIN_LIST_CURSOR 0x00221E20u
#define LEVEL_LIST_CURSOR OPENRAC_LDATA(0, 0x00222EE0u)

static uint64_t picture_tex0(uint32_t frame, int width, int height) {
    uint64_t tw = 0, th = 0;
    while ((1 << tw) < width) {
        tw++;
    }
    while ((1 << th) < height) {
        th++;
    }
    return (uint64_t)((frame >> 8) & 0x3FFFu) | ((uint64_t)((width >> 6) & 0x3F) << 14) | (tw << 26)
           | (th << 30) | (1ull << 34);
}

static int draw_picture(
    gaddr cursor, int pixels, int frame, int width, int height, uint64_t* tex0_out
) {
    if (!openrac_frame_native() || width <= 0 || height <= 0 || width > 1024 || height > 1024) {
        return 0;
    }
    /* Only intercept uploads targeting the active draw framebuffer; off-screen VRAM uploads (such
     * as 0x00300000 in func_0054C8B0) must still run the game's GS transfers. */
    if ((uint32_t)frame != GREF(uint32_t, DRAW_BUFFER_ADDR)) {
        return 0;
    }
    const gaddr src = openrac_guest_ram_address((gaddr)(uint32_t)pixels);
    const uint32_t bytes = (uint32_t)width * (uint32_t)height * 4u;
    if (src == 0 || bytes > openrac_guest_ram_size || src > openrac_guest_ram_size - bytes) {
        return 0;
    }
    openrac_frame_anchor_at(cursor);
    const openrac_game_ui_image image = {
        src,
        0,
        (uint16_t)width,
        (uint16_t)height,
        32,
        0,
        {0, 0},
    };
    const float wider = openrac_game_picture_wider();
    if (wider > 1.001f) {
        /* Uniform aspect-preserving cover-crop across the whole wide target (FrameCommand's 2D
         * coordinate space defaults to 512x448): fills 16:9 edge-to-edge without a 4:3 box or
         * horizontal stretch; cap vertical crop at 1.5x so ultra-wide does not over-crop. */
        const float crop = wider < 1.5f ? wider : 1.5f;
        const float margin = 448.0f * (crop - 1.0f) * 0.5f;
        const float rect[4] = {0.0f, -margin, 512.0f, 448.0f + margin};
        openrac_frame_picture_image(
            &image, rect, 0x80808080u, OPENRAC_BLEND_OPAQUE | OPENRAC_PICTURE_WHOLE
        );
    } else {
        openrac_frame_picture_image(&image, NULL, 0x80808080u, OPENRAC_BLEND_OPAQUE);
    }
    *tex0_out = picture_tex0((uint32_t)frame, width, height);
    return 1;
}

int func_004E7E58(int pixels, int frame, int width, int height) {
    uint64_t tex0;
    if (!draw_picture(MAIN_LIST_CURSOR, pixels, frame, width, height, &tex0)) {
        return func_004E7E58__game(pixels, frame, width, height);
    }
    return (int)tex0;
}

int func_L00_00679840(int pixels, int frame, int width, int height) {
    uint64_t tex0;
    if (!draw_picture(LEVEL_LIST_CURSOR, pixels, frame, width, height, &tex0)) {
        return func_L00_00679840__game(pixels, frame, width, height);
    }
    return (int)tex0;
}
