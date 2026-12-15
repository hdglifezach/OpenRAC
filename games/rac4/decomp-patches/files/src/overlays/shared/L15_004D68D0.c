#include "common.h"

extern s32 D_0021DDB8;
extern struct {
    u8 pad[0xC];
    s16 unkC;
} D_00247880;
extern s32 func_L15_004D6800(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0045D7B0(s32, s32, s32, s32, f32, f32, f32, f32);

void func_L15_004D68D0(u8 *arg0, s32 arg1) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    s32 v0;

    if (arg1 == 0) {
        s32 a0 = D_0021DDB8;
        if (a0 - 0xE10 < *(s32 *)(s0 + 0x220)) {
            return;
        }
        if (a0 - 0x384 < *(s32 *)(s0 + 0x21C)) {
            return;
        }
        if (D_00247880.unkC != 0) {
            return;
        }
    }

    v0 = func_L15_004D6800(s0 + 0x224, 0x11, 0x2B01, 0x2B07, 0x2B06, 0x2B23, 0x2B24, 0x2B25,
        0x2B26, 0x2B2C, 0x2B2E, 0x2B30, 0x2B32, 0x2B37, 0x2B38, 0x2B3F, 0x2B40, 0x2B41, 0x2B04);
    *(s32 *)(s0 + 0x218) = v0;
    if (v0 >= 0) {
        *(s32 *)(s0 + 0x220) = D_0021DDB8;
        *(s32 *)(s0 + 0x21C) = D_0021DDB8;
        func_0045D7B0(*(s16 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
    }
}
