#include "common.h"
#include "vu0.h"

extern f32 func_00473AE8(f32);
extern vu0_q func_00477F80(vu0_q, vu0_q, s32, f32);
extern void func_L01_00470528(u8 *, u8 *);

void func_L01_00470450(u8 *arg0) {
    u8 *s3 = *(u8 **)(arg0 + 0xAC);
    vu0_q s0 = *(vu0_q *)(s3 + 0x10);
    vu0_q s1 = *(vu0_q *)(s3 + 0x20);

    *(vu0_q *)(s3 + 0x30) = func_00477F80(s0, s1, 0, func_00473AE8(*(f32 *)(s3 + 0x54)));
    *(f32 *)(s3 + 0x54) += *(f32 *)(s3 + 0x58);
    func_L01_00470528(arg0, s3 + 0x30);
    if (0.9f < *(f32 *)(s3 + 0x54)) {
        *(s32 *)(s3 + 0x50) = 1;
    } else {
        *(s32 *)(s3 + 0x50) = 0;
    }
    if (1.0f <= *(f32 *)(s3 + 0x54)) {
        *(f32 *)(s3 + 0x54) = 1.0f;
        *(s16 *)(s3 + 0x4C) = 1;
    }
}
