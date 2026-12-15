#include "common.h"

extern void func_L00_007647B0(s32);
extern s32 func_0045E038(s32);
extern s32 func_L00_00719A28(s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 D_00220D14;
extern s32 D_00171D44[];
s32 D_gp_a = 0;
s32 D_gp_b = 0;

s32 func_L00_00752E40(void) {
    s32 v;

    func_L00_007647B0(0x6C);
    v = func_0045E038(0x1CAA);
    if (func_L00_00719A28(D_00220D14, 0, v, 3, 0, 1, 0, 0.6f) == 1) {
        D_00171D44[0] = D_gp_a;
        func_L00_007647B0(0x6D);
        D_gp_b = 7;
    } else {
        func_L00_007647B0(0x6E);
    }
    return 1;
}
