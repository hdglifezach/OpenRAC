#include "common.h"

extern void *D_00399690[];
extern s32 func_L01_0047EDC8(s32);
extern void func_L01_004409B0(void *);
extern s32 D_0022239C;
extern void func_L01_00491680(void *);
extern void func_004493E8(s32 *, void (*)(void *), void *);

void func_L01_0047F050(void *arg0) {
    s32 i;

    for (i = 0; i < 0x19; i++) {
        if (func_L01_0047EDC8(i) == 0) {
            func_L01_004409B0(D_00399690[i]);
        }
    }
    func_004493E8(&D_0022239C, func_L01_00491680, arg0);
}
