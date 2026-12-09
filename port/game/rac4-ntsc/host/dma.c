/* SPDX-License-Identifier: GPL-3.0-or-later
 * Native boundary for Deadlocked's VIF0 DMA-chain submission.
 * Identified from the retail routine's channel-0 CHCR/QWC/TADR accesses.
 * It caches the unmasked chain address and waits for synchronous completion.
 */
#include <stdint.h>
#include <string.h>
#include "openrac/guest.h"
#include "openrac/game_host.h"
#include "openrac/game_lib.h"

/* The DMA wait mask and the last VIF0 chain: the front end's (main.elf) at 0x002206E8/0x002206EC,
 * a level's where level 0's copy keeps them (0x0021FFDC/0x0021FFE0), paired with the loaded level. */
static gaddr wait_mask(void) {
    return openrac_game_loaded_overlay() == OPENRAC_OVERLAY_EXE ? 0x002206E8u
                                                                : OPENRAC_LDATA(0, 0x0021FFDCu);
}

static gaddr last_vif0_chain(void) {
    return openrac_game_loaded_overlay() == OPENRAC_OVERLAY_EXE ? 0x002206ECu
                                                                : OPENRAC_LDATA(0, 0x0021FFE0u);
}

void rac4_vu0_set_vif0_block(uint32_t ee_block_addr); /* vu0_blocks2.c */

static gaddr list_buffers(void) {
    return openrac_game_loaded_overlay() == OPENRAC_OVERLAY_EXE ? 0x00221E18u
                                                                : OPENRAC_LDATA(0, 0x00222ED8u);
}

int func_004E7450(int address) {
    static int submitted_to_native_renderer;
    const uint32_t chain = (uint32_t)address;
    rac4_vu0_set_vif0_block(chain & 0x0FFFFFFFu);
    uint32_t previous;
    memcpy(&previous, G(last_vif0_chain()), sizeof previous);
    if (submitted_to_native_renderer && chain == previous) {
        return (int)previous;
    }
    openrac_lib_sceDmaSend(0x10008000u, chain & 0x0FFFFFFFu);
    /* The retail VIF0 path has no game-registered DMAC callback. Its native
     * renderer hand-off is synchronous, so retire the corresponding bit in
     * Deadlocked's DMA wait mask here. */
    uint32_t pending;
    memcpy(&pending, G(wait_mask()), sizeof pending);
    pending &= ~1u;
    memcpy(G(wait_mask()), &pending, sizeof pending);
    memcpy(G(last_vif0_chain()), &chain, sizeof chain);
    submitted_to_native_renderer = 1;
    return 0;
}

/* The levels' copy of func_004E7450 (catalogue row "main", level 0's place first): the same
 * hand-off. Retail polls VIF0's CHCR.STR, which nothing clears in the port. */
int func_L00_00678CD0(int address) {
    return func_004E7450(address);
}

/* Deadlocked submits its title-frame VIF0 work before this VIF1 chain, then
 * waits on bit 0 of 0x2206E8. Native sends are synchronous; after the retail
 * VIF1 interrupt handler has run, retire the paired VIF0 wait as well. */
void rac4_program_probe(void); /* program.c */

int func_00139DA0(gaddr channel, gaddr chain) {
    if (channel == 0x10008000u) {
        rac4_vu0_set_vif0_block(chain & 0x0FFFFFFFu);
    }
    openrac_lib_sceDmaSend(channel, chain);
    if (channel == 0x10009000u) {
        rac4_program_probe();
        /* Notify the frame recorder which alternating display-list buffer will be built next. */
        const gaddr bufs = list_buffers();
        if (bufs != 0 && bufs + 8u <= 0x02000000u) {
            const gaddr b0 = GREF(gaddr, bufs);
            const gaddr b1 = GREF(gaddr, bufs + 4u);
            const gaddr next_buf = (chain == b0) ? b1 : b0;
            if (next_buf != 0 && next_buf < 0x02000000u) {
                openrac_frame_list_begin(next_buf);
            }
        }
        /* func_004E7708 sets bits 0-4 of the wait mask for the chain it sends; the retail VIF1
         * handler (func_004E8168) clears them as the chain's IRQ tags arrive (0x201..0x208 one
         * bit each, 0x200 all five), reading VIF1's CHCR and TADR, which the port does not keep.
         * The native send is whole and synchronous: every tag has arrived, so retire all five.
         * Without this the level loader's func_004F3898 waits on bits 0x2/0xC for ever. */
        uint32_t pending;
        memcpy(&pending, G(wait_mask()), sizeof pending);
        pending &= ~0x1Fu;
        memcpy(G(wait_mask()), &pending, sizeof pending);
    }
    return 0;
}
