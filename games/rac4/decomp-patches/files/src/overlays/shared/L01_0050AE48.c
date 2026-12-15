#include "common.h"

extern void func_00488980(u8 *, f32, f32, f32);
extern s32 func_L01_0050ADF0(u8 *);
extern void func_L01_0050AF48(u8 *, s32, s32, s32);

void func_L01_0050AE48(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    s32 a1;

    func_00488980(arg0, 0.00775701925f, 0.00775701925f, 0.41887906f);
    a1 = *(s32 *)(s0 + 0x798);
    if (a1 > 0) {
        func_L01_0050AF48(arg0, a1, -1, 0);
    } else {
        func_L01_0050AF48(arg0, func_L01_0050ADF0(arg0), -1, 0);
    }
}
