#include "common.h"

extern volatile s32 D_0021DDB8;
extern s32 func_L15_004D6800(u8 *, s32, s32, s32);
extern void func_0045D7B0(s32, s32, s32, s32, f32, f32, f32, f32);

void func_L15_004D6F40(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    s32 res;

    if (*(s32 *)(s0 + 0x250) > 0) {
        return;
    }
    res = func_L15_004D6800(s0 + 0x24C, 2, 0x2B0C, 0x2B0D);
    *(s32 *)(s0 + 0x218) = res;
    if (res >= 0) {
        *(s32 *)(s0 + 0x250) = D_0021DDB8;
        *(s32 *)(s0 + 0x21C) = D_0021DDB8;
        func_0045D7B0(*(s16 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
    }
}
