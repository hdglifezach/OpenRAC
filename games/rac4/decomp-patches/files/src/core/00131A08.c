/* cflags: -O2 -G8 */
/* from E:/OpenRAC-Deadlocked/OpenRAC/games/rac3/decomp/src\boot_elf\core\12A950.c */
#include "common.h"


s32 func_00131A08(void) {
    s32 r;
    do {
        u32 vpu;
        r = 0;
        if (*(volatile u32 *)0x10009000 & 0x100) {
            r = 1;
        }
        if (*(volatile u32 *)0x1000A000 & 0x100) {
            r |= 2;
        }
        if (*(volatile u32 *)0x10003C00 & 3) {
            r |= 4;
        }
        __asm__ __volatile__(".set push\n\t.set noreorder\n\tcfc2.ni %0, $vi29\n\t.set pop" : "=r"(vpu));
        if (vpu & 0x100) {
            r |= 8;
        }
        if (*(volatile u32 *)0x10003020 & 0xC00) {
            r |= 0x10;
        }
    } while (r != 0);
    return 0;
}

