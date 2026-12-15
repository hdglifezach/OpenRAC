#include "common.h"

extern void func_L01_0045B6A0(u8 *);
extern u8 *func_00453EB0(s32);
extern s32 func_004E1F90(s32, s32, u8 *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern s32 D_00222A98;
extern void func_L01_0045C4F8(void *);

void func_L01_0045BA88(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);
    u8 *v1;
    s32 s2;

    func_L01_0045B6A0(arg0);
    if (*(s32 *)(*(u8 **)(s1 + 0x5F0) + 0x50) != 0) {
        return;
    }
    s2 = 0;
    v1 = func_00453EB0(*(s16 *)(s1 + 0x620));
    if (v1 != NULL && arg0 == *(u8 **)(v1 + 0x1C)) {
        s2 = *(u8 *)(v1 + 0x10) != 0;
    }
    if (s2 == 0) {
        *(s32 *)(s1 + 0x620) = func_004E1F90(11, 4, arg0);
    }
    func_004493E8(&D_00222A98, func_L01_0045C4F8, arg0);
}
