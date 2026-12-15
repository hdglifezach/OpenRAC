#include "common.h"

typedef void (*Fn)(u8 *);
extern s32 func_L00_005D6FC8(void);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
extern s32 D_0021DE80;
s32 D_gp_a = 0;

s32 func_L00_00755AD8(u8 *arg0) {
    if (func_L00_005D6FC8() == 0xB) {
        func_0047F568(0x10, 1, 4, 0, 0);
        D_0021DE80 = 6;
        (*(Fn *)(*(u8 **)(arg0 + 0x58) + 0x140))(arg0);
        return 1;
    }
    if (func_L00_005D6FC8() == 0x12) {
        D_gp_a = 1;
        return 1;
    }
    return 0;
}
