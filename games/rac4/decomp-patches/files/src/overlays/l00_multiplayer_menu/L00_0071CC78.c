#include "common.h"

extern void func_L00_0071BE28(u8 *, s32, u32);
extern s32 func_0045E038(s32);
extern void func_00504F68(s32, s32);
extern void func_L00_0071B3C8(u8 *);
extern void func_L00_0071BEB8(u8 *, s32, s32, s32, u32);
extern u8 D_00171DF5[];

#define VT(o, off) (*(u8 **)((o) + 0x58) + (off))
#define SHOW(off, n) (*(s32 (**)(u8 *, s32, s32))VT(*(u8 **)(arg0 + (off)), 0x20))(*(u8 **)(arg0 + (off)), n, 0)
#define HIDE(off) (*(s32 (**)(u8 *, s32))VT(*(u8 **)(arg0 + (off)), 0x54))(*(u8 **)(arg0 + (off)), 0)
#define SCALE(off) (*(s32 (**)(u8 *, f32, f32))VT(*(u8 **)(arg0 + (off)), 0x48))(*(u8 **)(arg0 + (off)), f, f)

void func_L00_0071CC78(u8 *arg0) {
    u8 *vt;
    s32 v;
    f32 f;

    func_L00_0071BE28(arg0, 0x14, 0xFFFFFFFF);
    vt = *(u8 **)(*(u8 **)(arg0 + 0xB8) + 0x58);
    v = func_0045E038(0x1014);
    (*(s32 (**)(u8 *, s32))(vt + 0xE8))(*(u8 **)(arg0 + 0xB8), v);
    HIDE(0xB8);
    SHOW(0xB8, 2);
    SHOW(0xBC, 2);
    SHOW(0xB0, 1);
    SHOW(0xB4, 1);
    HIDE(0xC0);
    SHOW(0xC0, 2);
    HIDE(0xC4);
    SHOW(0xC4, 2);
    HIDE(0xC8);
    SHOW(0xC8, 2);
    HIDE(0xCC);
    SHOW(0xCC, 2);
    if (D_00171DF5[0] == 5) {
        f = 0.89999998f;
        SCALE(0xC8);
        SCALE(0xC4);
    }
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x10, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x11, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0xF, 0);
    func_L00_0071BEB8(arg0, 0, 1, 9, 0xA);
    func_L00_0071BEB8(arg0, 1, 2, 3, 0xFFFFFFFF);
    func_L00_0071B3C8(arg0);
    arg0[0x260] = 1;
    arg0[0x270] = 1;
}
