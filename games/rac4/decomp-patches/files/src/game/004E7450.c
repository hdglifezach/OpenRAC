/* rac3 twin: func_003A9348 */
#include "common.h"

s32 D_2206EC = 0;
extern void func_004535E0(s32);

void func_004E7450(u32 a) {
    if ((s32)a == D_2206EC) {
        return;
    }
    while (*(volatile u32 *)0x10008000 & 0x100) {
        func_004535E0(0x10);
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = a & 0xFFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
    D_2206EC = a;
    while (*(volatile u32 *)0x10008000 & 0x100) {
        func_004535E0(0x10);
    }
}
