#include "common.h"
#include "vu0.h"

extern u8 *func_0046B930(s32, s32);
extern void func_0047B320(u8 *, s32, vu0_q, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_0046BDD0(u8 *);

void func_L01_00426C08(vu0_q arg0, vu0_q arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    u8 *s0 = func_0046B930(0x1A53, 1);

    if (s0 != NULL) {
        *(u8 *)(s0 + 0x30) = 0xFF;
        *(u16 *)(s0 + 0x32) = 0xFF;
        *(u8 *)(s0 + 0x31) = 1;
        *(vu0_q *)(s0 + 0x10) = arg0;
        *(u8 *)(s0 + 0x20) = 0;
        func_0047B320(s0, 0x1F, arg1, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 0, 0xA, arg2, arg3, arg4, arg5, arg6, -1.0f, 1.0f, 1.0f);
        func_0046BDD0(s0);
    }
}
