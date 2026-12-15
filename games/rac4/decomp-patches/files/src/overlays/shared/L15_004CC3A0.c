#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

extern s32 func_00473A88(u8 *, s32, s32);

void func_L15_004CC3A0(u8 *arg0, u128 *arg1) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);

    if (*(u8 *)(arg0 + 0x20) != 2) {
        func_00473A88(arg0, 2, -1);
        *(f32 *)(s0 + 0x50) = 1.0f / 60.0f;
    }
    *(u128 *)(s0 + 0x10) = *arg1;
}
