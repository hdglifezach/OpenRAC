/* cflags: @ee29 -O2 -G0 */
/* from E:/OpenRAC-Deadlocked/OpenRAC/games/rac3/decomp/src\boot_elf\core\12D930.c */
#include "common.h"


u32 func_00139E28(volatile u32 *reg)
{
    u32 old;
    u32 enable;
    s32 di;
    u32 sync;

    di = func_0012D420();
    enable = *(volatile u32 *)0x1000F520;
    if (!(enable & 0x10000)) {
        *(volatile u32 *)0x1000F590 = enable | 0x10000;
    }
    sync = *(volatile u32 *)0x1000E000;
    old = *reg;
    *reg = old & 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = enable;
    if (di) {
        func_0012D470();
    }
    return old;
}

