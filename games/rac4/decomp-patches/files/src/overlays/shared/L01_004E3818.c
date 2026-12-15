/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_00453B10(f32, f32);

void func_L01_004E3818(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);
    vu0_q v1 = *(vu0_q *)(arg0 + 0x10);
    vu0_q v0 = *(vu0_q *)(*(u8 **)(s1 + 0x320) + 0x10);
    f32 hi = 1.5707964f;
    f32 lo = -hi;
    f32 f0;

    f0 = func_00453B58(func_004539F0(vec_x(v0) - vec_x(v1), vec_y(v0) - vec_y(v1)), *(f32 *)(arg0 + 0xF8));
    f0 = (hi < f0) ? hi : f0;
    f0 = (lo > f0) ? lo : f0;
    if ((*(u16 *)(arg0 + 0x34) & 0x8000) != 0) {
        f0 = -f0;
    }
    f0 = func_00453B10(f0, *(f32 *)(s1 + 0x508));
    f0 = (hi < f0) ? hi : f0;
    f0 = (lo > f0) ? lo : f0;
    *(f32 *)(s1 + 0x508) = f0;
}
