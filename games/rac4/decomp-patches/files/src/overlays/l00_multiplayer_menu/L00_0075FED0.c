#include "common.h"

extern void func_L00_0071BE28(u8 *, s32, u32);
extern void func_00504F68(s32, s32);
extern void func_L00_0071B3C8(u8 *);
extern void func_L00_0071BEB8(u8 *, s32, s32, s32, s32);
extern s32 func_L00_0077A740(void);
extern s32 func_L00_0077A748(void);
extern s32 func_L00_0077A758(void);
extern void func_0011A518(s32, s32, s32);
extern void func_L00_0070A0C8(s32);
extern void func_L00_0070A138(s32);
extern u8 D_00220A21;
extern u8 D_00220A20;

#define VC(o, off, ...) (*(s32 (**)(u8 *, s32, s32))(*(u8 **)((o) + 0x58) + (off)))(o, __VA_ARGS__)
#define SHOW(off) VC(*(u8 **)(arg0 + (off)), 0x20, 1, 0)

void func_L00_0075FED0(u8 *arg0) {
    func_L00_0071BE28(arg0, 0x31, 0xFFFFFFFF);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 7, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 8, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 6, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x1A, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x1B, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x19, 0);
    func_L00_0071B3C8(arg0);
    func_L00_0071BEB8(arg0, 0x47, 1, 0x2E, 0x2D);
    SHOW(0xB8);
    SHOW(0xC0);
    SHOW(0xC8);
    SHOW(0xD0);
    *(s32 *)(arg0 + 0x268) = func_L00_0077A740();
    *(s32 *)(arg0 + 0x26C) = func_L00_0077A748();
    *(s32 *)(arg0 + 0x270) = func_L00_0077A758();
    if (*(s32 *)(arg0 + 0xA4) != 0x1D) {
        *(s32 *)(arg0 + 0x230) = 0xC;
        *(u8 *)(arg0 + 0x8000 + 0x3B4A) = 0;
        *(s32 *)(arg0 + 0x274) = 0;
        *(s32 *)(arg0 + 0x260) = 0;
        *(s32 *)(arg0 + 0x264) = 0;
        *(u8 *)(arg0 + 0x27C) = 0;
        *(u8 *)(arg0 + 0x27D) = 0;
        *(u8 *)(arg0 + 0x27E) = 0;
        *(u8 *)(arg0 + 0x27F) = 0;
        *(s32 *)(arg0 + 0x278) = -1;
        func_0011A518((s32)(arg0 + 0xBB54), 0, 0xF0);
        func_0011A518((s32)(arg0 + 0xBC44), 0, 0x5A);
    }
    SHOW(0xB0);
    SHOW(0xB4);
    D_00220A21 = 1;
    D_00220A20 = 1;
    func_L00_0070A0C8(*(s32 *)(arg0 + 0xB4));
    func_L00_0070A138(*(s32 *)(arg0 + 0xB0));
}
