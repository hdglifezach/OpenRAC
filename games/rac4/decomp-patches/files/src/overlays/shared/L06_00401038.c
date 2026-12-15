#include "common.h"

extern s32 func_L06_004010A8(u8 *);
extern void func_00473A88(u8 *, s32, s32);

void func_L06_00401038(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    s32 id;

    *(f32 *)(s0 + 0x4) = 1.0f;
    id = *(s32 *)(s0 + 0x10);
    *(f32 *)(s0 + 0x0) = *(f32 *)(arg0 + 0x18);
    *(s16 *)(s0 + 0x18) = -1;
    if (id != -1) {
        *(s32 *)(s0 + 0x14) = func_L06_004010A8(arg0);
    }
    func_00473A88(arg0, 1, -1);
}
