#include "common.h"

struct D24788C {
    u8 pad[0x8C];
    s16 unk8C;
};

extern volatile s32 D_0021DDB8;
extern struct D24788C D_0024788C;
extern s32 func_L15_004D6800(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0045D7B0(s32, s32, s32, s32, f32, f32, f32, f32);

void func_L15_004D6E48(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    s32 a0 = D_0021DDB8;
    s32 res;

    if (a0 - 18000 < *(s32 *)(s0 + 0x248)) {
        return;
    }
    if (a0 - 900 < *(s32 *)(s0 + 0x21C)) {
        return;
    }
    if (D_0024788C.unk8C != 0) {
        return;
    }
    res = func_L15_004D6800(s0 + 0x24C, 10, 0x2AFF, 0x2B02, 0x2B03, 0x2B08, 0x2B0A, 0x2B0B, 0x2B0E, 0x2B0F, 0x2B22, 0x2B2F);
    *(s32 *)(s0 + 0x218) = res;
    if (res >= 0) {
        *(s32 *)(s0 + 0x248) = D_0021DDB8;
        *(s32 *)(s0 + 0x21C) = D_0021DDB8;
        func_0045D7B0(*(s16 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
    }
}
