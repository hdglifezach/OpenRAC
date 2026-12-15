#include "common.h"

extern void func_L02_0047EB30(u8 *arg0, s32 arg1, f32 a, f32 b);
extern s32 D_00222590;
extern s32 D_0022259C;
extern s32 D_00223730;
s32 D_00223734 = 0;

/* Copies two globals, then calls func_L02_0047EB30 twice with fixed parameters. */
void func_L02_0047EAB8(u8 *arg0) {
    D_00223730 = D_00222590;
    D_00223734 = D_0022259C;
    func_L02_0047EB30(arg0, 8, 2.5f, 0.0f);
    func_L02_0047EB30(arg0, 6, 1.2f, 0.5235988f);
}
