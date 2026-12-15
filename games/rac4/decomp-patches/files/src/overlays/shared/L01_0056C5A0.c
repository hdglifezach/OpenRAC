#include "common.h"
#include "vu0.h"

extern u8 D_003B7478[];
extern u8 D_0024B080[];
extern u8 D_0024AF80[];
extern u8 *func_00510BE8(s32);
extern s32 func_L01_0056F250(s32, u8 *, s32, vu0_q *, u8 *);
extern s32 func_L01_0056C7E8(vu0_q, u8 *, u8 *, u8 *);
extern void func_L01_00573B80(u8 *, f32, f32, f32);
extern void func_L01_00572B30(u8 *, u8 *, s32, f32);

s32 func_L01_0056C5A0(u8 *arg0, u8 *arg1, u8 *arg2) {
    u8 *s0;
    u8 *s1;
    u8 *v0;
    vu0_q sp0;
    s32 s2;

    if (arg0 == NULL || arg1 == NULL || arg2 == NULL) {
        return 0;
    }
    if (*(s16 *)arg0 <= 0 && *(s32 *)(arg0 + 4) == -1) {
        return 0;
    }

    s0 = arg2 + 0x2A0;
    s1 = func_00510BE8(0);
    v0 = func_00510BE8(0);
    if (func_L01_0056F250(*(s32 *)(s1 + 0x2EF0), s0, *(s32 *)(v0 + 0x2EF0), &sp0, D_003B7478) == 0) {
        return 0;
    }

    s2 = func_L01_0056C7E8(sp0, arg0, arg1, arg2);
    if (s2 == 0) {
        return 0;
    }

    func_L01_00573B80(D_0024B080, vec_x(sp0), vec_y(sp0), 1.0f);
    func_L01_00572B30(D_0024B080, D_0024AF80, 0, *(f32 *)(func_00510BE8(0) + 0xA8));
    return s2;
}
