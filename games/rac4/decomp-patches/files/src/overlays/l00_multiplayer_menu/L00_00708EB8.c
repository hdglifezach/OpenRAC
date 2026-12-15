#include "common.h"

extern u8 *D_002233A4;
extern s32 func_L00_00765498(s32, s32, s32, s32, s32);
extern s32 func_0045E038(s32);
extern s32 func_L00_00719A28(s32, s32, s32, s32, s32, s32, s32, f32);
s32 D_gp_a = 0;
u8 D_gp_b = 0;

s32 func_L00_00708EB8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 a;
    s32 r;

    a = D_gp_a;
    r = func_L00_00765498(*(s32 *)(D_002233A4 + 0x34), arg0, arg1, arg2, arg3);
    if (r == 0 && D_gp_b != 0) {
        s32 x = func_0045E038(0x12D3);
        s32 y = func_0045E038(0x12D0);

        func_L00_00719A28(a, x, y, 4, 0, 0, 0, 0.6f);
    }
    return r;
}
