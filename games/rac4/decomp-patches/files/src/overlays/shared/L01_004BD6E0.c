#include "common.h"
#include "vu0.h"

extern u8 D_0039EC48[];
extern void func_00484098(u8 *);
extern void func_00488870(u8 *, f32, f32, f32, f32);
extern void func_004888E0(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00488980(u8 *, f32, f32, f32);
extern void func_004844E0(u8 *, void *, s32);
extern void func_00473A88(u8 *, s32, s32);
extern s32 func_L01_004BDD78(u8 *);

s32 func_L01_004BD6E0(u8 *arg0) {
    u8 *s0;

    if (*(u8 *)(arg0 + 0x20) != 0) {
        return 0;
    }

    s0 = *(u8 **)(arg0 + 0xAC);
    func_00484098(arg0);
    func_00488870(arg0, 0.7f, 0.1f, 0.8f, 1.5f);
    func_004888E0(arg0, 0.0044444446f, 0.0044444446f, 0.021666667f, 0.09166667f, 0.0f, 0.0f, 0.0f);
    func_00488980(arg0, 3.1415927f / 1200.0f, 3.1415927f / 1200.0f, 0.052359883f);
    func_004844E0(arg0, D_0039EC48, 0);
    *(s32 *)(s0 + 0x50) |= 0x302;
    *(f32 *)(s0 + 0x60) = 0.75f;
    *(f32 *)(s0 + 0x64) = 1.25f;
    *(f32 *)(s0 + 0x74) = 15.0f;
    *(vu0_q *)(s0 + 0x3B0) = *(vu0_q *)(arg0 + 0x10);
    *(s32 *)(s0 + 0x34C) = 0;
    *(u8 *)(arg0 + 0x30) = 0xFF;
    func_00473A88(arg0, 1, 0);
    if (func_L01_004BDD78(arg0) != 0) {
        *(u8 *)(arg0 + 0x31) = 0;
        *(u16 *)(arg0 + 0x34) |= 3;
        *(s32 *)(arg0 + 0x98) = 0;
    }
    return 1;
}
