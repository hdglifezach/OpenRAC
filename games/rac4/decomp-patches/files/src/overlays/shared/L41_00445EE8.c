#include "common.h"

extern u8 *D_0021DFF0;
extern void func_0046BDD0(void *);
extern void func_00473A88(void *, s32, s32);
extern s32 func_004535A0(void *);
extern void func_L41_00445E10(void *, s32);

void func_L41_00445EE8(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0xAC);

    switch (arg0[0x20]) {
    case 0: {
        u8 *g = D_0021DFF0;

        if (g[9] == 0 && g[0x2F] == 0) {
            func_0046BDD0(arg0);
        } else {
            arg0[0x30] = 0xFF;
            func_00473A88(arg0, 1, -1);
        }
        break;
    }
    case 1:
        if (func_004535A0(s + 0x44) != 0) {
            func_L41_00445E10(arg0, *(s32 *)(s + 0x40));
            *(f32 *)(s + 0x44) = 10.0f;
        }
        break;
    }
}
