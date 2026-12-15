#include "common.h"

extern s32 D_0021DD9C;
extern void func_0046C978(u8 *, s32, u8 *);
extern void func_L00_005969A8(u8 *, u8 *, s32, f32, f32, f32, f32);

void func_L01_004116F0(u8 *arg0) {
    u8 *a0 = *(u8 **)(*(u8 **)(arg0 + 0xAC) + 0x40);
    s32 (*fn)(u8 *) = *(s32 (**)(u8 *))(*(u8 **)(a0 + 0x14) + 0x4C);

    if (fn(a0) == D_0021DD9C) {
        u8 buf[0x10];
        func_0046C978(arg0, 0, buf);
        func_L00_005969A8(arg0, buf, 0x76, 1.0f, 0.0f, 0.0f, 0.9f);
    }
}
