#include "common.h"
#include "vu0.h"

extern void func_004771B0(u8 *, s32);
extern void func_L00_0061E6E0(u8 *, s32, s32);
extern void func_L01_0059B5C0(u8 *, u8 *, s32, f32, f32);
extern void func_004851A0(u8 *);

void func_L01_00487540(u8 *arg0) {
    u8 *s1;

    if (*(u8 *)(arg0 + 0x20) == 9 || *(u8 *)(arg0 + 0x20) == 7) {
        return;
    }
    s1 = *(u8 **)(arg0 + 0xAC);
    func_004771B0(arg0, 0);
    if (((*(u8 *)(arg0 + 0x34) ^ 1) & 1) != 0) {
        func_L00_0061E6E0(arg0, 5, -1);
    }
    if (*(u8 **)(s1 + 0x2C0) != NULL) {
        *(vu0_q *)(*(u8 **)(s1 + 0x2C0) + 0x10) = *(vu0_q *)(arg0 + 0x10);
    }
    func_L01_0059B5C0(arg0, s1 + 0x340, 1, 0.03f, 0.3f);
    func_004851A0(arg0);
}
