#include "common.h"

extern s32 func_L00_00709318(s32, s32, s32);
extern void func_L00_00709378(s32, s32);
extern s32 D_004D7588[];
extern s32 D_003F3D58[];
u8 D_gp_a = 0;

void func_L00_0070A530(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        D_003F3D58[i] = func_L00_00709318(D_004D7588[i], 0, 0);
        for (j = 0; j < 2; j++) {
            func_L00_00709378(D_003F3D58[i], j);
        }
    }
    D_gp_a = 1;
}
