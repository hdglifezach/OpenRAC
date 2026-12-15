#include "common.h"
#include "vu0.h"

extern f32 func_004539F0(f32, f32);
extern void func_0047F8A0(u8 *, vu0_q, s32, f32, f32);

void func_L01_005AB2A0(u8 *arg0, vu0_q arg1, vu0_q arg2, f32 arg3) {
    vu0_q v = *(vu0_q *)(arg0 + 0x10);
    f32 x = vec_x(arg2);
    f32 y = vec_y(arg2);

    func_0047F8A0(arg0, arg1, 0, arg3, func_004539F0(x - vec_x(v), y - vec_y(v)));
}
