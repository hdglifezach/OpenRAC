/* cflags: @divpad */
/* Scales *arg1 by arg0's +0x34, then maps *arg2 through 8000 / x, a linear fit from arg0, a clamp to 50..1000 and 8000 / x again. */
#include "common.h"

void func_0014EAA0(u8 *arg0, f32 *arg1, f32 *arg2) {
    f32 lo = 50.0f;
    f32 hi = 1000.0f;

    *arg1 = *arg1 * *(f32 *)(arg0 + 0x34);
    *arg2 = 8000.0f / *arg2;
    *arg2 = *arg2 * *(f32 *)(arg0 + 0x18) * *(f32 *)(arg0 + 0x30) + *(f32 *)(arg0 + 0x1C);
    if (*arg2 < lo) {
        *arg2 = lo;
    }
    if (*arg2 > hi) {
        *arg2 = hi;
    }
    *arg2 = 8000.0f / *arg2;
}
