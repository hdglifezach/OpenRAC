/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_L00_0071BE28(u8 *, s32, u32);
extern void func_L00_0071BEB8(u8 *, s32, s32, s32, u32);
extern void func_00504F68(s32, s32);
extern void func_L00_0071B3C8(u8 *);
extern s32 func_0045E038(s32);
extern void func_L00_0070A0C8(s32);
extern void func_L00_0070A138(s32);
extern void func_L00_00767A50(s32, s32);
extern u8 D_00220A20;
extern u8 D_00220A21;
extern u8 *D_002233A4[];

void func_L00_00721FD8(u8 *arg0) {
    u8 one;
    s32 vt;

    func_L00_0071BE28(arg0, 0x14, 0xFFFFFFFF);
    one = 1;
    func_L00_0071BEB8(arg0, 0, 1, 9, 10);
    func_L00_0071BEB8(arg0, 1, 2, 3, 0xFFFFFFFF);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x10, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x11, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0xF, 0);
    func_L00_0071B3C8(arg0);
    vt = *(s32 *)(*(s32 *)(arg0 + 0xB8) + 0x58);
    (*(void (**)(s32, s32))(vt + 0xE8))(*(s32 *)(arg0 + 0xB8), func_0045E038(0x1010));
    (*(void (**)(s32, s32, s32))(*(s32 *)(*(s32 *)(arg0 + 0xB8) + 0x58) + 0x20))(*(s32 *)(arg0 + 0xB8), 3, 0);
    (*(void (**)(s32, s32))(*(s32 *)(*(s32 *)(arg0 + 0xB8) + 0x58) + 0x54))(*(s32 *)(arg0 + 0xB8), 0);
    (*(void (**)(s32, s32))(*(s32 *)(*(s32 *)(arg0 + 0xC4) + 0x58) + 0xE8))(*(s32 *)(arg0 + 0xC4), 0);
    (*(void (**)(s32, s32, s32))(*(s32 *)(*(s32 *)(arg0 + 0xC0) + 0x58) + 0x20))(*(s32 *)(arg0 + 0xC0), 1, 0);
    (*(void (**)(s32, s32, s32))(*(s32 *)(*(s32 *)(arg0 + 0xB4) + 0x58) + 0x20))(*(s32 *)(arg0 + 0xB4), 1, 0);
    (*(void (**)(s32, s32, s32))(*(s32 *)(*(s32 *)(arg0 + 0xB0) + 0x58) + 0x20))(*(s32 *)(arg0 + 0xB0), 1, 0);
    D_00220A20 = one;
    D_00220A21 = one;
    func_L00_0070A0C8(*(s32 *)(arg0 + 0xB0));
    func_L00_0070A138(*(s32 *)(arg0 + 0xB4));
    *(s32 *)(arg0 + 0x268) = 0;
    *(s32 *)(arg0 + 0x260) = 0;
    func_L00_00767A50(*(s32 *)(D_002233A4[0] + 0x3C), 0);
    *(u8 *)(arg0 + 0x264) = one;
    *(u8 *)(arg0 + 0x274) = 0;
}
