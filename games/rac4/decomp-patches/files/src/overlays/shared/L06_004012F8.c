/* cflags: @divpad -ffast-math */
#include "common.h"

extern f32 func_L05_0063C670(void *, s32);

f32 func_L06_004012F8(u8 *arg0) {
    f32 v = func_L05_0063C670(arg0 + 0x10, 0) - 20.0f;
    f32 d = 10.0f;

    v = v / d;
    v = (v < 1.0f) ? v : 1.0f;
    return (v > 0.0f) ? v : 0.0f;
}
