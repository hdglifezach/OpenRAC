#include "common.h"
#include "vu0.h"

extern f32 func_00472690(void);
extern void func_L01_004B6EB8(u8 *);
extern void func_L01_005BAE58(u8 *, u8 *, s32, f32, f32);
extern void func_L01_005A8A28(u8 *);
extern void func_L01_004B70D0(u8 *);
extern void func_L01_004B76B8(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern void func_L01_0059B5C0(u8 *, u8 *, s32, f32, f32);

void func_L01_004B6BA8(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    *(u8 *)(s1 + 0x616) = 0;
    *(s16 *)(s1 + 0x5E4) = 0;
    *(vu0_q *)(s1 + 0x590) = *(vu0_q *)(arg0 + 0x10);
    *(s32 *)(s1 + 0x604) = 0;
    *(f32 *)(s1 + 0x600) = func_00472690();
    *(s16 *)(s1 + 0x5EA) = -1;
    func_L01_004B6EB8(arg0);
    func_L01_005BAE58(arg0, arg0 + 0x10, 0x8000, 1.0f, 4.0f);
    func_L01_005A8A28(arg0);
    if (*(u8 *)(s1 + 0x60D) != 0) {
        func_L01_004B70D0(arg0);
        func_00473A88(arg0, 2, 2);
    } else {
        func_L01_004B76B8(arg0);
        func_00473A88(arg0, 0x12, 6);
    }
    func_L01_0059B5C0(arg0, s1 + 0x490, 1, 0.03f, 0.3f);
    func_L01_0059B5C0(arg0, s1 + 0x510, 2, 0.03f, 0.3f);
}
