#include "common.h"
#include "vu0.h"

extern u8 D_004C22F0[];

f32 func_004725D8(f32, f32);
void func_00480EC8(u8 *, vu0_q, f32);
f32 func_0046C060(u8 *);
void func_L01_00592EB8(u8 *, s32, s32, s32, s32, s32, f32, f32, f32);
void func_00481100(u8 *, u8, s32);
void func_00480FB8(u8 *, s32, u8 *, s32, s32, s32, f32);

s32 func_L01_004C2178(u8 *arg0, s32 arg1) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    switch (arg1) {
        case 0:
            *(f32 *)(s1 + 0x498) = func_004725D8(1.7f, 1.7f);
            break;
        case 1:
            func_00480EC8(arg0, *(vu0_q *)(s1 + 0x500), *(f32 *)(s1 + 0x498) * (1.0f / 60.0f));
            if (func_0046C060(arg0) >= 11.0f && func_0046C060(arg0) <= 13.0f) {
                func_L01_00592EB8(arg0, 2, 0x801, 0, 1, 0, 1.0f, (f32)*(u8 *)(s1 + 0x352), 2.0f);
            }
            if (func_0046C060(arg0) >= 19.0f) {
                func_00481100(arg0, *(u8 *)(s1 + 0x123), 0);
            }
            break;
        case 4:
            func_00480FB8(arg0, 0xC, D_004C22F0, 0, 0, 0, 0.0f);
            break;
    }

    return 1;
}
