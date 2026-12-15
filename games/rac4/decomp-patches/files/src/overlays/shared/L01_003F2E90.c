#include "common.h"

extern f32 func_004725D8(f32, f32);
extern void func_L01_003F1D48(u8 *, f32);

void func_L01_003F2E90(u8 *arg0) {
    if (*(f32 *)(*(u8 **)(arg0 + 0xAC) + 0x2C) > 2.0f) {
        func_L01_003F1D48(arg0, func_004725D8(0.3f, 0.5f));
    }
}
