#include "common.h"

typedef void (*Fn)(void);
extern u8 D_00220A21;
extern u8 D_00220A20;
extern void func_L00_0071B478(u8 *);
extern void func_L00_0071BE80(u8 *);

void func_L00_00759198(u8 *arg0) {
    u8 *p;

    D_00220A21 = 0;
    D_00220A20 = 0;
    p = *(u8 **)(arg0 + 0x2A8);
    (*(void (**)(u8 *))(*(u8 **)(p + 0x58) + 0x140))(p);
    {
        u8 t = arg0[0x2AC];
        *(u8 *)(*(u8 **)(arg0 + 0x2A8) + 0xA8) = t;
    }
    {
        u8 t = arg0[0x2AD];
        *(u8 *)(*(u8 **)(arg0 + 0x2A8) + 0xA9) = t;
    }
    *(s32 *)(*(u8 **)(arg0 + 0x2A8) + 0x250) = *(s32 *)(arg0 + 0x2B0);
    *(s32 *)(*(u8 **)(arg0 + 0x2A8) + 0x254) = *(s32 *)(arg0 + 0x2B4);
    func_L00_0071B478(arg0);
    func_L00_0071BE80(arg0);
}
