/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);

void func_L01_004B6FB0(u8 *arg0, vu0_q arg1) {
    vu0_q v0 = *(vu0_q *)(arg0 + 0x10);
    u8 *s1 = *(u8 **)(arg0 + 0xAC);
    f32 f3;

    f3 = func_00453B58(func_004539F0(vec_x(arg1) - vec_x(v0), vec_y(arg1) - vec_y(v0)), *(f32 *)(arg0 + 0xF8));
    if ((*(u16 *)(arg0 + 0x34) & 0x8000) == 0) {
        f3 = -f3;
    }
    f3 = (f3 < 1.5707964f) ? f3 : 1.5707964f;
    f3 = (f3 > -1.5707964f) ? f3 : -1.5707964f;
    *(f32 *)(s1 + 0x4F0) = f3 * 0.25f;
    *(f32 *)(s1 + 0x570) = f3 * 0.75f;
}
