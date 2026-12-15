#include "common.h"

extern u8 D_0026CD00[];
extern u8 *D_0026CD40[];
extern void func_0046F448(u8 *);
s32 D_gp_idx = 0;

void func_L00_005E0ED0(void) {
    u8 *p;

    if (D_0026CD00[D_gp_idx] != 0) {
        p = D_0026CD40[D_gp_idx];
        if (p != 0) {
            if (p[0x31] != 0 && (p[0x20] & 0x80) == 0) {
                goto skip;
            }
            func_0046F448(p);
        }
    }
skip:
    D_gp_idx++;
    if (D_gp_idx == 0x20) {
        D_gp_idx = 0;
    }
}
