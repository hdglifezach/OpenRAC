#include "common.h"

extern void func_0046C978(u8 *, s32, f32 *);

void func_L01_004B7068(u8 *arg0) {
    f32 buf[4];
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    if (s1[0x60D] != 0) {
        func_0046C978(arg0, 0, buf);
        *(f32 *)(s1 + 0x294) = buf[2] - *(f32 *)(arg0 + 0x18);
    } else {
        *(f32 *)(s1 + 0x294) = *(f32 *)(s1 + 0x5FC) * 0.5f;
    }
}
