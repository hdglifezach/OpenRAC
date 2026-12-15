#include "common.h"

extern u8 D_00222A98;
extern void func_L01_00441AB0(void);
extern void func_0046BDD0(u8 *);
extern s32 func_00453568(u8 *);
extern s32 func_00472590(s32, s32);
extern void func_004493E8(u8 *, void (*)(void), u8 *);

void func_L01_004414B0(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);
    u8 *o;

    *(u16 *)(arg0 + 0x6A) = *(u16 *)(arg0 + 0x6A) + 1;
    if (arg0 == 0 || arg0[0x20] == 0xFE || arg0[0x20] == 0xFD
        || (o = *(u8 **)(arg0 + 0xB8)) == 0 || o[0x20] == 0xFE || o[0x20] == 0xFD
        || *(u16 *)(arg0 + 0x6A) >= *(s16 *)(s1 + 0xC)) {
        func_0046BDD0(arg0);
        return;
    }
    if (func_00453568(s1 + 0xF) != 0) {
        s1[0xE] ^= 1;
        s1[0xF] = func_00472590(2, 4);
    }
    func_004493E8(&D_00222A98, func_L01_00441AB0, arg0);
}
