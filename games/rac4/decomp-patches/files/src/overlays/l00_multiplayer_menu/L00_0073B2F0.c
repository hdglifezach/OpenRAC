#include "common.h"

extern s32 func_L00_00709318(void *, s32, s32);
extern void func_L00_00709378(s32, s32);
extern u8 D_0073D928[];
extern u8 D_0073D9E8[];
extern s32 D_00223400;
extern s32 D_00223404;

void func_L00_0073B2F0(void) {
    s32 i;

    D_00223400 = func_L00_00709318(D_0073D928, 0, 0);
    D_00223404 = func_L00_00709318(D_0073D9E8, 0, 0);
    for (i = 0; i < 2; i++) {
        func_L00_00709378(D_00223400, i);
        func_L00_00709378(D_00223404, i);
    }
}
