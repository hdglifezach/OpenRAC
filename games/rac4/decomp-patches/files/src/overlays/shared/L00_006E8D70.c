/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin rac3 (tier C: struct offsets/size differ); ported via speedup/port_full.py, constants 0x4500/0x44EF/0x1A14 -> 0x31F0/0x31CF/0x266D by hand */
#include "common.h"


extern void func_L00_005BCAE0(void *, s32, s32);
extern void *func_L00_006EBB80(u8 *p);
extern u8 D_004B5A10[];

void func_L00_006E8D70(u8 *p) {
    func_L00_005BCAE0(p, 0, 0x31F0);
    func_L00_006EBB80(p);
    *(u8 **)(p + 0x14) = D_004B5A10;
    *(u8 *)(p + 0x266D) = 1;
    *(u8 *)(p + 0x31CF) = 5;
}
