#include "common.h"

extern s32 D_0021E6D4;
extern s32 D_0021E6D8;
extern u8 *D_0021E6B8;
extern s32 func_00510BE8(s32);

void func_L15_004DD590(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);

    if (D_0021E6D4 == 0 && D_0021E6D8 == 1) {
        if (*(s32 *)(s0 + 0x280) == func_00510BE8(0)) {
            *(s32 *)(s0 + 0x280) = func_00510BE8(1);
            *(s32 *)(s0 + 0x284) = func_00510BE8(0);
        } else {
            *(s32 *)(s0 + 0x280) = func_00510BE8(0);
            *(s32 *)(s0 + 0x284) = func_00510BE8(1);
        }
        *(s32 *)(s0 + 0x1C4) = *(s32 *)(*(u8 **)(s0 + 0x280) + 0x2EF0);
        *(s32 *)(s0 + 0x1C8) = *(s32 *)(*(u8 **)(s0 + 0x284) + 0x2EF0);
    } else {
        *(s32 *)(s0 + 0x280) = func_00510BE8(0);
        *(s32 *)(s0 + 0x284) = 0;
        *(s32 *)(s0 + 0x1C4) = *(s32 *)(D_0021E6B8 + 0x2EF0);
        *(s32 *)(s0 + 0x1C8) = 0;
    }
}
