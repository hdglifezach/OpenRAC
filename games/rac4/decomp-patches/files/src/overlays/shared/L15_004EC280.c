#include "common.h"

void *D_gp_obj = 0;
extern s32 D_0021E6D4;
extern s32 D_0021E6D8;
extern s32 D_00222500;
extern s32 D_0021E6BC;
extern s32 D_0021E7B4;
extern void func_L15_004EC300(void);
extern void func_00473A88(void *, s32, s32);
extern void func_0045C630(void);

void func_L15_004EC280(s32 arg0) {
    if (arg0 != 0) {
        func_L15_004EC300();
        func_00473A88(D_gp_obj, 7, -1);
    } else {
        s32 a0 = 1;
        if (D_0021E6D4 == 0 && D_0021E6D8 == 1) {
            a0 = 0x15;
        }
        D_00222500 = a0;
        D_0021E6BC = 1;
        D_0021E7B4 = 0;
    }
    func_0045C630();
}
