/* cflags: -ffast-math */
#include "common.h"

void *D_gp_prev = 0;
s32 D_gp_frame = 0;
extern s32 D_0021DDB8;
extern s32 D_0022249C;
extern void func_L11_003FEB88(void *);
extern void func_004493E8(s32 *, void (*)(void *), void *);

void func_L11_003FEBC8(u8 *arg0) {
    u8 *a2 = *(u8 **)(arg0 + 0xAC);
    f32 one = 1.0f;
    f32 f0 = *(f32 *)(a2 + 0x60);
    f32 zero = 0.0f;
    f0 = f0 > one ? one : f0;
    f0 = f0 < zero ? zero : f0;
    *(f32 *)(a2 + 0x60) = f0;
    {
        s32 v1 = D_0021DDB8;
        if (v1 != D_gp_frame) {
            D_gp_frame = v1;
            D_gp_prev = arg0;
            *(s32 *)(a2 + 0x64) = 0;
            func_004493E8(&D_0022249C, func_L11_003FEB88, 0);
        } else {
            *(void **)(a2 + 0x64) = D_gp_prev;
            D_gp_prev = arg0;
        }
    }
}
