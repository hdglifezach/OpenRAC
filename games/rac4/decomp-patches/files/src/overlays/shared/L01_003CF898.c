#include "common.h"

extern f32 func_004725D8(f32, f32);
extern void func_0046C978(u8 *, s32, u8 *);
extern void func_00473A88(u8 *, s32, s32);

s32 func_L01_003CF898(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);

    if (s0 == NULL) {
        if (*(u8 *)(arg0 + 0x20) == 0) {
            *(u8 *)(arg0 + 0x20) += 1;
        }
        return 1;
    }
    if (*(u8 *)(arg0 + 0x20) != 0) {
        return 0;
    }
    *(f32 *)(s0 + 0xC) = func_004725D8(0.01f, 0.14f);
    *(s32 *)(s0 + 0x18) = 0x7C;
    *(s32 *)(s0 + 0x4) = -1;
    func_0046C978(arg0, 0, s0 + 0x30);
    func_00473A88(arg0, 1, -1);
    return 1;
}
