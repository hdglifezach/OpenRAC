#include "common.h"

extern void func_L01_00513E78(u8 *arg0);
s32 D_002214D8 = 0;
s32 D_002214DC = 0;
s32 D_002214E0 = 0;
s32 D_002214E8[2] = {0, 0};
s32 D_002214F0[2] = {0, 0};
s32 D_002214F8[2] = {0, 0};

/* First call: marks the object started and fills its state block from the globals, then runs func_L01_00513E78. */
void func_L05_004C00B8(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0xAC);

    if (*(u8 *)(arg0 + 0x20) == 0) {
        *(u8 *)(arg0 + 0x20) = 1;
        *(s32 *)(s + 0x14) = (s32)D_002214E8;
        *(s32 *)(s + 0x10) = (s32)D_002214F0;
        *(s32 *)(s + 0xC) = 2;
        *(s32 *)(s + 4) = D_002214D8;
        *(s32 *)(s + 0x18) = D_002214DC;
        *(s32 *)(s + 0x1C) = D_002214E0;
        *(s32 *)(s + 8) = (s32)D_002214F8;
        *(s32 *)s = 0;
        *(s32 *)(s + 0x20) = D_002214DC;
    }
    func_L01_00513E78(arg0);
}
