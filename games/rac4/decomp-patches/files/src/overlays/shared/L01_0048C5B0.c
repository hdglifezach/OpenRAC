#include "common.h"
#include "vu0.h"

extern void func_L01_0048C2C0(void *, vu0_q, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 D_0022239C;
extern void func_L01_0048E050(void *);
extern void func_004493E8(s32 *, void (*)(void *), void *);

void func_L01_0048C5B0(void *arg0) {
    func_L01_0048C2C0(arg0, 0, 1.0f, -5.0f, 0x1E, 7, 5, 5, 0xFF, 0);
    func_004493E8(&D_0022239C, func_L01_0048E050, arg0);
}
