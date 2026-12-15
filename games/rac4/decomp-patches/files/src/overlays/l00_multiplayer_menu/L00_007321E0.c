/* NOTE: permuter (jellyfin output-0-4) hand-cleaned: zero temp + dst hoisted above the D_0021DB84 test; EXACT incl. 108 B, no orphan words ignored. */
#include "common.h"

extern s32 D_0021DE10;
extern u8 *D_0021DB84;
extern u8 *D_0021DB88;
extern void func_0011A370(u8 *, u8 *, s32);

void func_L00_007321E0(u8 *arg0) {
    s32 zero;
    *(s32 *)(arg0 + 0x28) = 0;
    zero = 0;
    if (D_0021DE10 == zero) {
        u8 *dst = arg0 + 0x2D;
        if (D_0021DB84 != zero) {
            arg0[0x2C] = *D_0021DB88;
            func_0011A370(dst, D_0021DB84, arg0[0x2C]);
            return;
        }
    }
    arg0[0x2C] = 8;
}
