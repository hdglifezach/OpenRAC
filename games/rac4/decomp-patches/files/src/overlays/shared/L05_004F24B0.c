#include "common.h"

extern void func_L05_004F2518(u8 *);
extern s32 func_L05_004F32E0(u8 *);
extern void func_00486E68(u8 *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern s32 D_0022289C;
extern void func_L05_004F3320(void *);

void func_L05_004F24B0(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    func_L05_004F2518(arg0);
    if (func_L05_004F32E0(arg0) == 0) {
        *(u8 *)(s1 + 0x85) = 2;
        func_00486E68(arg0);
        func_004493E8(&D_0022289C, func_L05_004F3320, arg0);
    }
}
