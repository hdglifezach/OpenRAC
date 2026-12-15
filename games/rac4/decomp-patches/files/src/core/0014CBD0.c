/* cflags: @divpad */
#include "common.h"

extern f32 func_00136638(f32 value);

/* Maps -10 * func_00136638(1 - t) (t clamped to (0,1)) onto 0..1 between arg0 and arg1. */
f32 func_0014CBD0(f32 arg0, f32 arg1, f32 arg2) {
    f32 v;

    if (arg2 <= 0.0f) {
        arg2 = 1.0e-6f;
    }
    if (1.0f <= arg2) {
        arg2 = 0.99999899f;
    }
    v = func_00136638(1.0f - arg2) * -10.0f;
    if (v < arg0) {
        v = 0.0f;
    } else if (arg1 < v) {
        v = 1.0f;
    } else {
        v = (v - arg0) / (arg1 - arg0);
    }
    return v;
}
