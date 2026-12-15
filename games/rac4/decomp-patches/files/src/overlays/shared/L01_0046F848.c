#include "common.h"
#include "vu0.h"

extern s32 D_0021DE10;
extern s32 D_0023ED58[];
extern void func_00478018(u8 *, s32, vu0_q, u8 *, u8 *, u8 *);
extern void func_00473FE8(vu0_q, s32, s32, f32, f32);

void func_L01_0046F848(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    func_00478018(arg0, *(s32 *)(s1 + 0x70), *(vu0_q *)(arg0 + 0x10), arg0 + 0xF0, arg0 + 0x10, arg0 + 0xF0);
    if (D_0021DE10 == 7) {
        func_00473FE8(*(vu0_q *)(arg0 + 0x10), 0, 0, 0.5f, 32.0f);
        if (D_0023ED58[0] == 0) {
            *(s32 *)(s1 + 0x70) = 0;
        }
    }
}
