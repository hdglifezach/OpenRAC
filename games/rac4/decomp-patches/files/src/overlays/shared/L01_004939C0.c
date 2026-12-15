#include "common.h"
#include "vu0.h"

extern u8 *func_0046B930(s32, s32);
extern void func_0046BDD0(u8 *);
extern void func_L01_00493B48(u8 *, s32);
extern void func_0046C1D8(u8 *, u16 *, u16 *);
extern void func_00473DE0(u8 *, s32);
extern void func_004706F0(u8 *);

void func_L01_004939C0(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    u8 *v0;
    u16 sp0;
    s32 sp4;
    u16 v1;

    v0 = func_0046B930(0x24AE, 0x80);
    *(u8 **)(s0 + 0x60) = v0;
    if (v0 == NULL) {
        func_0046BDD0(arg0);
        return;
    }

    *(s32 *)(s0 + 0x64) = 0;
    func_L01_00493B48(arg0, 1);
    *(s32 *)(arg0 + 0x98) = 0;
    *(u8 *)(arg0 + 0x31) = 1;
    *(u16 *)(arg0 + 0x34) &= ~1;
    func_0046C1D8(arg0, &sp0, &sp4);
    v1 = sp0;
    *(u16 *)(arg0 + 0x74) = v1;
    *(u16 *)(*(u8 **)(s0 + 0x60) + 0x74) = v1;
    func_00473DE0(*(u8 **)(s0 + 0x60), 0x24AE);
    func_004706F0(*(u8 **)(s0 + 0x60));
    *(u16 *)(*(u8 **)(s0 + 0x60) + 0x34) |= 1;
    *(u8 *)(*(u8 **)(s0 + 0x60) + 0x31) = 0;
    *(s32 *)(*(u8 **)(s0 + 0x60) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(s0 + 0x60) + 0x24) + 0x10);
    *(u8 *)(*(u8 **)(s0 + 0x60) + 0x20) = 5;
    *(u8 *)(*(u8 **)(s0 + 0x60) + 0x30) = 0x40;
    *(u16 *)(*(u8 **)(s0 + 0x60) + 0x32) = 0x40;
    *(vu0_q *)(*(u8 **)(s0 + 0x60) + 0xF0) = *(vu0_q *)(arg0 + 0xF0);
    *(f32 *)(s0 + 0x54) = 4.0f;
    *(s32 *)(s0 + 0x58) = 1;
    *(u16 *)(arg0 + 0x36) |= 0x10;
}
