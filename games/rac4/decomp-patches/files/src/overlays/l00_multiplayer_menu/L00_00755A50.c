#include "common.h"

typedef void (*Fn)(u8 *);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
extern s32 D_0021DE80;
s32 D_gp_a = 0;

void func_L00_00755A50(u8 *arg0) {
    func_0047F568(0x10, 1, 1, 0, 0);
    D_0021DE80 = 6;
    (*(Fn *)(*(u8 **)(arg0 + 0x58) + 0x140))(arg0);
    D_gp_a = 3;
}
