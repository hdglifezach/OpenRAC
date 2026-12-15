#include "common.h"

extern void func_L01_00513E78(u8 *arg0);
extern s32 D_0039D730[];
extern s32 D_0039D748[];
extern s32 D_0039D760[];
s32 D_002214F8 = 0;
s32 D_002214FC = 0;
s32 D_00221500 = 0;

/* First call: marks the object started and fills its state block from the globals, then runs func_L01_00513E78. */
void func_L02_00405428(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0xAC);

    if (*(u8 *)(arg0 + 0x20) == 0) {
        *(u8 *)(arg0 + 0x20) = 1;
        *(s32 *)(s + 0x14) = (s32)D_0039D730;
        *(s32 *)(s + 0x10) = (s32)D_0039D748;
        *(s32 *)(s + 0xC) = 0;
        *(s32 *)(s + 4) = D_002214F8;
        *(s32 *)(s + 0x18) = D_002214FC;
        *(s32 *)(s + 0x1C) = D_00221500;
        *(s32 *)(s + 8) = (s32)D_0039D760;
        *(s32 *)s = 0;
        *(s32 *)(s + 0x20) = D_002214FC;
    }
    func_L01_00513E78(arg0);
}
