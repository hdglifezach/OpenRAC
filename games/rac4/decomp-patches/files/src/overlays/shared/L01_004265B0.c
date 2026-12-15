#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

extern u128 func_0047ADF0(u128, u128, f32);
extern u32 func_00441088(void *, void *, s32, s32, s32);

s32 func_L01_004265B0(u8 *arg0, u8 *arg1) {
    u128 tmp;

    if (arg1 == NULL) {
        return 0;
    }
    tmp = func_0047ADF0(*(u128 *)(arg0 + 0x10), *(u128 *)(arg0 + 0x10), -0.5f);
    return func_00441088(&tmp, arg1 + 0xF0, 0x1002, 0, 0) == 0;
}
