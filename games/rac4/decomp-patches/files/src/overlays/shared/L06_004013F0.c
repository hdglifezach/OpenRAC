/* cflags: -ffast-math */
#include "common.h"

u8 *D_gp_objs = 0;
extern s32 D_00222398;
extern void func_L06_00401460(void *);
extern void func_004493E8(s32 *, void (*)(void *), void *);

void func_L06_004013F0(u8 *arg0) {
    u8 *a3 = *(u8 **)(arg0 + 0xAC);
    s32 a1 = *(s32 *)(a3 + 0x10);

    if (a1 != -1) {
        u8 *v1 = D_gp_objs + (a1 << 8);
        f32 f1 = *(f32 *)(a3 + 0x4);
        f32 f0 = *(f32 *)(*(u8 **)(v1 + 0xAC) + 0x4);
        if ((f0 > f1 ? f0 : f1) < 0.995f) {
            func_004493E8(&D_00222398, func_L06_00401460, arg0);
        }
    }
}
