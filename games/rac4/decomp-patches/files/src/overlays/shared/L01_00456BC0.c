/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"

struct Unk24 {
    u8 pad0[0x48];
    s32 unk48[8];
};

extern void func_0046F2B0(u8 *, s32, s32, s32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_00483340(u8 *);

void func_L01_00456BC0(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    s32 v0;
    s32 v1;

    if (*(u8 **)(s0 + 0x290) == NULL) {
        return;
    }

    *(vu0_q *)(*(u8 **)(s0 + 0x290) + 0x10) = *(vu0_q *)(arg0 + 0x10);
    *(vu0_q *)(*(u8 **)(s0 + 0x290) + 0xF0) = *(vu0_q *)(arg0 + 0xF0);
    func_0046F2B0(
        *(u8 **)(s0 + 0x290),
        (*(struct Unk24 **)(*(u8 **)(s0 + 0x290) + 0x24))->unk48[*(u8 *)(arg0 + 0x54)],
        *(u8 *)(arg0 + 0x54),
        0,
        *(f32 *)(arg0 + 0x44)
    );
    v0 = func_00472590(-9, 9);
    v1 = (s32)((f32)*(u8 *)(arg0 + 0x23) * 0.3f) + v0;
    if (v1 > 0xFF) {
        v1 = 0xFF;
    }
    if (v1 < 0) {
        v1 = 0;
    }
    *(u8 *)(*(u8 **)(s0 + 0x290) + 0x23) = v1;
    *(f32 *)(s0 + 0x294) += 0.02f;
    if (func_00483340(arg0) != 1 && *(u8 *)(arg0 + 0x20) != 4) {
        f32 a = *(f32 *)(s0 + 0x294);
        f32 b = 1.03f;
        *(f32 *)(s0 + 0x294) = (a > b) ? b : a;
    }
    *(f32 *)(*(u8 **)(s0 + 0x290) + 0x70) = *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24) * *(f32 *)(s0 + 0x294);
    *(f32 *)(arg0 + 0x70) = *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24) * *(f32 *)(s0 + 0x294);
}
