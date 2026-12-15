#include "common.h"

struct D24788C {
    u8 pad[0x8C];
    s16 unk8C;
};

extern volatile s32 D_0021DDB8;
extern struct D24788C D_0024788C;
extern s32 func_L15_004D6800(u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void func_0045D7B0(s32, s32, s32, s32, f32, f32, f32, f32);

void func_L15_004D6A00(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    s32 a0 = D_0021DDB8;
    s32 res;

    if (a0 - 3600 < *(s32 *)(s0 + 0x228)) {
        return;
    }
    if (a0 - 900 < *(s32 *)(s0 + 0x21C)) {
        return;
    }
    if (D_0024788C.unk8C != 0) {
        return;
    }
    res = func_L15_004D6800(s0 + 0x22C, 6, 0x2B00, 0x2B05, 0x2B2B, 0x2B2D, 0x2B3E, 0x2B42);
    *(s32 *)(s0 + 0x218) = res;
    if (res >= 0) {
        *(s32 *)(s0 + 0x228) = D_0021DDB8;
        *(s32 *)(s0 + 0x21C) = D_0021DDB8;
        func_0045D7B0(*(s16 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
    }
}
