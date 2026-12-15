/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin rac3 func_L39 (tier C: struct offsets differ, 0x60->0x58, 0x384->0x2A4); ported via speedup/port_full.py, offsets fixed by hand */
#include "common.h"


void func_L00_0071AF88(void *, s32);
void func_L00_0070C3E0(void *, s32);
extern u8 D_004BBD20[];

void func_L00_0072BD18(void *arg0, s32 arg1) {
    *(void **)((u8 *)arg0 + 0x58) = D_004BBD20;
    func_L00_0070C3E0(arg0 + 0x2A4, 2);
    func_L00_0071AF88(arg0, arg1);
}
