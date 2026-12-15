#include "common.h"

extern void func_0045C580(void);
extern void func_L00_005C54A8(s32, s32);
extern s32 func_0045E038(s32);
extern void func_L00_005C5550(s32, s32, s32, s32);
extern void func_0047F568(s32, s32, s32, s32, s32);
extern s32 D_0021E680;
s32 D_gp_state = 0;

void func_L00_00755970(u8 *arg0) {
    s32 a;
    s32 b;

    func_0045C580();
    func_L00_005C54A8(0x20, 0x10);
    a = func_0045E038(0x8E3);
    b = func_0045E038(0x8DF);
    func_L00_005C5550(a, b, func_0045E038(0x11E9), 0);
    func_0047F568(4, 1, 8, 0, 0);
    D_0021E680 = 6;
    (*(void (**)(u8 *))(*(u8 **)(arg0 + 0x58) + 0x140))(arg0);
    D_gp_state = 5;
}
