#include "common.h"
#include "vu0.h"

extern u8 *func_0046B930(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(u8 *, s32, s32);

u8 *func_L01_00463428(vu0_q arg0, vu0_q arg1, s32 arg2, f32 arg3, f32 arg4) {
    u8 *s1 = func_0046B930(0x2455, 0x20);
    u8 *s0;
    f32 f20;
    f32 f21;

    if (s1 == NULL) {
        return NULL;
    }
    s0 = *(u8 **)(s1 + 0xAC);
    *(u16 *)(s1 + 0x32) = 0x20;
    *(u8 *)(s1 + 0x30) = 0xFF;
    *(f32 *)(s1 + 0x70) *= arg4 * 0.4f;
    *(vu0_q *)(s1 + 0x10) = arg0;
    f20 = 0.104719765f;
    f21 = 0.20943953f;
    *(vu0_q *)(s0 + 0x0) = arg1;
    *(f32 *)(s0 + 0x10) = arg3;
    *(s16 *)(s0 + 0x14) = arg2;
    *(s16 *)(s0 + 0x16) = arg2 - 15;
    *(f32 *)(s0 + 0x18) = func_004725D8(f20, f21);
    *(f32 *)(s0 + 0x1C) = func_004725D8(f20, f21);
    func_00473A88(s1, 0, -1);
    return s1;
}
