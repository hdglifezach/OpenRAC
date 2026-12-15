/* cflags: @divpad */
/* Sums arg0 floats at arg1 and, when the sum exceeds 32767, scales them all so it equals 32767. */
#include "common.h"

void func_001505B0(s32 arg0, f32 *arg1) {
    f32 scale = 1.0f;
    f32 sum = 0.0f;
    s32 i;
    f32 *p;

    if (arg0 > 0) {
        p = arg1;
        i = arg0;
        do {
            sum += *p++;
        } while (--i != 0);
    }
    if (32767.0f < sum) {
        scale = 32767.0f / sum;
    }
    while (arg0-- > 0) {
        *arg1 = *arg1 * scale;
        arg1++;
    }
}
