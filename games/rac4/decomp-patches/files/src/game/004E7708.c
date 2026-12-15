#include "common.h"

s32 D_002206E8 = 0;
s32 D_00221E38_g = 0;
extern s32 D_221E38;
extern s32 D_221E28;
extern s32 D_221E2C;
extern s32 D_221E30;
extern s32 D_221E18[];
extern u32 *D_221E20;
extern s32 *func_00139AB8();
extern void func_00139DA0();
extern void func_00126E20();
extern void func_004E49D0();
extern void func_004E7688();
extern void func_004E7830(s32);

void func_004E7708(void) {
    s32 t;
    s32 flags;
    s32 lim;
    s32 c;
    s32 *r;
    t = (s32)D_221E20 - D_221E18[D_221E2C];
    flags = D_002206E8 | 0x1F;
    lim = D_221E38;
    if (lim < t) lim = t;
    D_002206E8 = flags;
    c = D_221E28 < t;
    D_221E30 = t;
    D_00221E38_g = lim;
    if (c == 0 || D_221E2C == 0) {
        D_221E20[0] = 0x70000000;
        D_221E20[1] = 0;
        D_221E20[2] = 0;
        D_221E20[3] = 0;
        r = func_00139AB8(1);
        *r |= 0xC0;
        func_00126E20(0);
        func_00139DA0(r, D_221E18[D_221E2C]);
        if (c != 0) {
            func_004E7830(1);
            func_004E7688();
        }
    } else {
        *(volatile s32 *)&D_002206E8 = 0;
        func_004E49D0();
    }
}
