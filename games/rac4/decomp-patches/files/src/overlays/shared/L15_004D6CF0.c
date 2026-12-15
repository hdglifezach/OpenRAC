#include "common.h"

extern s32 D_0021DDB8;
extern s16 D_0024788C[];
s32 D_gp_time = 0;
extern s32 func_L15_004D6800();
extern void func_0045D7B0(s32, s32, s32, s32, f32, f32, f32, f32);

void func_L15_004D6CF0(u8 *arg0, f32 arg1) {
    u8 *s0;
    f32 ratio;
    f32 lim = 0.1f;

    s0 = *(u8 **)(arg0 + 0xAC);
    if (D_0021DDB8 - 0x1518 < *(s32 *)(s0 + 0x240)) {
        return;
    }
    if (D_0021DDB8 - 0x384 < *(s32 *)(s0 + 0x21C)) {
        return;
    }
    if (D_0024788C[0] != 0) {
        return;
    }
    if (arg1 > 50.0f) {
        *(s32 *)(s0 + 0x218) = func_L15_004D6800(s0 + 0x244, 3, 0x2B10, 0x2B11, 0x2B12);
    } else {
        f32 den = (f32)*(s32 *)(s0 + 0x54);
        ratio = *(f32 *)(s0 + 0x50) / den;
        if (ratio < lim) {
            *(s32 *)(s0 + 0x218) = func_L15_004D6800(s0 + 0x244, 2, 0x2B13, 0x2B14);
        } else {
            *(s32 *)(s0 + 0x218) = func_L15_004D6800(s0 + 0x244, 7, 0x2B1C, 0x2B1D, 0x2B1E, 0x2B1F, 0x2B20, 0x2B21, 0x2B1B);
        }
    }
    if (*(s32 *)(s0 + 0x218) >= 0) {
        *(s32 *)(s0 + 0x240) = D_gp_time;
        *(s32 *)(s0 + 0x21C) = D_0021DDB8;
        func_0045D7B0(*(s16 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
    }
}
