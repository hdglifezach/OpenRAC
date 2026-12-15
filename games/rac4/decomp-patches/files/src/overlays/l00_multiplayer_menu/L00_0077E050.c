#include "common.h"

extern u8 *D_00220D14;
extern s32 D_0021DD78;
extern u8 *D_0021DD74;
extern void func_0011A370(u8 *, s32, s32);
s32 D_gp_a = 0;

void func_L00_0077E050(s32 arg0, s32 *arg1) {
    u8 *g;
    s32 n;

    if (arg1 != 0) {
        if (arg1[4] == 0) {
            g = D_00220D14;
            g[0x5C] = 1;
            g[0x5D] = 0;
            n = arg1[3];
            if (n <= 0x10000) {
                D_0021DD78 = n;
                func_0011A370(D_0021DD74, arg1[2], arg1[3]);
            } else {
                D_gp_a = 0;
            }
            return;
        }
        if (arg1[4] != 2) {
            return;
        }
    }
    {
        u8 *h = D_00220D14;
        h[0x5D] = 1;
        h[0x5C] = 0;
    }
}
