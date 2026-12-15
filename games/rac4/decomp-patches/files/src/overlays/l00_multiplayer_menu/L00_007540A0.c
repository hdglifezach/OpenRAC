#include "common.h"

typedef struct { s32 a; s32 b; } P;
extern u8 D_00172160[];
extern s32 D_0021DDAC;
extern u8 *D_00220D14;
extern P D_002215E0[];
extern u8 D_0021F465;
u8 D_gp_byte = 0;

extern void func_L00_0071BE28(u8 *, s32, u32);
extern void func_L00_0069D318(s32, s32);
extern void func_00504F68(s32, s32);
extern void func_L00_0071B3C8(u8 *);
extern void func_L00_0071BEB8(u8 *, s32, s32, s32, s32);

#define VC(o, off, ...) (*(s32 (**)(u8 *, s32, s32))(*(u8 **)((o) + 0x58) + (off)))(o, __VA_ARGS__)
#define SHOW(off) VC(*(u8 **)(arg0 + (off)), 0x20, 2, 0)
#define HIDE(off) (*(s32 (**)(u8 *, s32))(*(u8 **)(*(u8 **)(arg0 + (off)) + 0x58) + 0x54))(*(u8 **)(arg0 + (off)), 0)

void func_L00_007540A0(u8 *arg0) {
    P t[1];
    s32 i = 0;
    u8 *r = D_00172160;

    *(s32 *)(r + 0x258) = 0;
    *(s32 *)(r + 0x25C) = 0;
    D_0021DDAC = 1;
    *(s32 *)(D_00220D14 + 0x60) = 1;
    *(s32 *)(r + 0x14) = 1;
    func_L00_0071BE28(arg0, 0x15, 0xFFFFFFFF);
    t[0] = D_002215E0[0];
    do {
        func_L00_0069D318(*(s32 *)(arg0 + 0x240) | t[i].a, t[i].b);
        i++;
    } while (i == 0);
    SHOW(0xB0);
    SHOW(0xB8);
    SHOW(0xBC);
    SHOW(0xC0);
    SHOW(0xC4);
    SHOW(0xC8);
    SHOW(0xCC);
    HIDE(0xD0);
    VC(*(u8 **)(arg0 + 0xD0), 0x20, arg0[0x2E0] ? 2 : 1, 0);
    HIDE(0xD4);
    HIDE(0xD8);
    HIDE(0xDC);
    func_L00_0071BEB8(arg0, 0x45, 1, 0x13, 0x14);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x12, 1);
    func_L00_0071B3C8(arg0);
    D_0021F465 = 0;
    arg0[0x2E8] = 0;
    D_gp_byte = 0;
}
