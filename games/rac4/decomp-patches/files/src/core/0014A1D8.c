/* cflags: @divpad */
#include "common.h"

extern void func_0014A230(s32 arg0, f32 a, f32 b);

/* Scales 0.54 and 0.46 by 2 / arg1 and passes them on to func_0014A230. */
void func_0014A1D8(s32 arg0, s32 arg1) {
    f32 s = 2.0f;
    s = s / (f32)arg1;
    func_0014A230(arg0, s * 0.54f, s * 0.46f);
}
