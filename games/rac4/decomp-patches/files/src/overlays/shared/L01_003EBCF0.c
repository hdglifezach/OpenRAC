/* cflags: -ffast-math */
#include "common.h"

f32 D_gp = 0.0f;
extern f32 func_00453B10(f32, f32);
extern s32 func_0046C978(u8 *, s32, u8 *);
extern f32 func_00453928(f32);
extern s32 func_00453C68(f32, u32, u32);
extern void func_L01_003EC1F0(u8 *);
extern s32 func_00452E98(u8 *, s32, s32, s32, f32, f32, f32);

void func_L01_003EBCF0(u8 *arg0) {
    u8 *s0;
    s32 c0;
    s32 c1;
    s32 c2;
    f32 a;
    f32 b;
    f32 c;
    f32 t;
    f32 half = 0.125f;
    f32 zero = 0.0f;

    s0 = *(u8 **)(arg0 + 0xAC);
    D_gp = func_00453B10(D_gp, half);
    s0 += 0x50;
    func_0046C978(arg0, 1, s0);
    t = (func_00453928(D_gp) + 1.0f) * 0.5f;
    a = t * 0.0625f + 0.0625f;
    c = t * 0.19999999f + 0.15f;
    b = t * half + half;
    c0 = func_00453C68(t, 0x2F007F00, 0x3F007F00);
    c1 = func_00453C68(t, 0x2F7F7F7F, 0x5F7F7F7F);
    c2 = func_00453C68(t, 0x10208040, 0x10208040);
    func_L01_003EC1F0(arg0);
    func_00452E98(s0, 0x31, c0, 1, b, half, zero);
    func_00452E98(s0, 0x31, c1, 1, a, 0.124f, zero);
    func_00452E98(s0, 0xB, c2, 1, c, 0.123f, zero);
}
