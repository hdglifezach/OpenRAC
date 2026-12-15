#include "common.h"
#include "vu0.h"

extern f32 func_004725D8(f32, f32);
extern void func_00473A88(u8 *, s32, s32);

s32 func_L01_00462CC8(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    if (s1 == NULL) {
        if (*(u8 *)(arg0 + 0x20) == 0) {
            *(u8 *)(arg0 + 0x20) += 1;
        }
        return 1;
    }
    if (*(u8 *)(arg0 + 0x20) != 0) {
        return 0;
    }
    *(u8 *)(arg0 + 0x30) = 0xFF;
    *(u16 *)(arg0 + 0x32) = 0x200;
    *(f32 *)(s1 + 0xC) = func_004725D8(0.01f, 0.12f);
    *(s32 *)(s1 + 0x4) = -1;
    *(vu0_q *)(s1 + 0x30) = *(vu0_q *)(arg0 + 0x10);
    func_00473A88(arg0, 1, -1);
    return 1;
}
