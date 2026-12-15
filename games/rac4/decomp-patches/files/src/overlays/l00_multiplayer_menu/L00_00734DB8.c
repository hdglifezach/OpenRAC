#include "common.h"

extern u8 D_00220A20;
extern u8 *D_002233A4;
extern void func_L00_0070A0C8(s32);
extern void func_L00_0070A138(s32);
extern void func_L00_0071B478(u8 *);
extern void func_L00_0071BE80(u8 *);
u8 D_gp_a = 0;

void func_L00_00734DB8(u8 *arg0) {
    D_00220A20 = 0;
    D_gp_a = 0;
    func_L00_0070A138(0);
    func_L00_0070A0C8(0);
    *(u8 *)(*(u8 **)(D_002233A4 + 0x44) + 0x14) = 0;
    func_L00_0071B478(arg0);
    func_L00_0071BE80(arg0);
}
