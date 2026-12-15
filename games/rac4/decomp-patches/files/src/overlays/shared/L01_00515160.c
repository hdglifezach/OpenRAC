#include "common.h"

extern struct {
    u8 pad[0x10];
    u16 unk10;
} D_001F44E0;
extern u8 D_001F87F0[];
extern s32 func_0054AB98(s32, s32 *);
extern void func_0045D7B0(s32, s32, s32, s32, f32, f32, f32, f32);

void func_L01_00515160(void) {
    s32 sp0;
    s32 v0;
    s32 v1;

    if (D_001F44E0.unk10 != 0) {
        return;
    }

    v0 = func_0054AB98(0x72, &sp0);
    v1 = (sp0 - 1) % 0x14;
    if (D_001F87F0[v0 * 0xC + v1 * 0x304 + 9] != 0) {
        func_0045D7B0(0x2AC0, 0x414, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        func_0045D7B0(0x2AC1, 0x415, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        func_0045D7B0(0x2AC2, 0x416, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        func_0045D7B0(0x2AC3, 0x417, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        func_0045D7B0(0x2AC4, 0x418, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
}
