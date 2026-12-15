#include "common.h"

extern f32 D_00222A50;
extern void func_004494E8(s32, s32);
f32 D_0021E85C = 0.0f;

void func_L01_00631C70(void) {
    D_0021E85C = 1.2f;
    if (D_00222A50 < 1.0f) {
        func_004494E8(6, 1);
    }
}
