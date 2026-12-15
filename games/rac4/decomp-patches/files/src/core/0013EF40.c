/* cflags: @ee29 -O2 -G0 */
/* NOTE: UYA twin func_00132A00; func_0013EC48 must be declared long (retail sign-extends the 64-bit result: dsll32/dsra32); cdtry --no-budget EXACT standalone */
#include "common.h"


extern void func_0013EFD8();
extern long func_0013EC48();

void func_0013EF40(u8 *p, s32 a1) {
    s32 t;
    func_0013EFD8(p, a1);
    a1 = a1 | 0x40000000;
    *(volatile u32 *)0x10002000 = a1;
    t = a1 & 0xF0000000;
    *(s32 *)(p + 0x82C) = t;
    if (t == 0x20000000 || t == 0x30000000 || t == 0x40000000) {
        *(s32 *)(p + 0x828) = 0;
    } else {
        *(s32 *)(p + 0x828) = 1;
    }
    {
        long r = func_0013EC48(p);
        *(s32 *)(p + 0x848) = (s32)r;
        *(s32 *)(p + 0x84C) = 0x20;
    }
}
