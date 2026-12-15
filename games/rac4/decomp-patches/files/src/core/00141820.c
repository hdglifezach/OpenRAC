/* cflags: @ee29 @eeas -O2 -G0 */
/* from E:/OpenRAC-Deadlocked/OpenRAC/games/rac3/decomp/src\boot_elf\core\1352E0.c */
#include "common.h"


typedef struct {
    u8 pad0[0x1C0];
    s32 f1C0;
    u8 pad1C4[0x828 - 0x1C4];
    s32 f828;
} Ctx_1352E0;

void func_00141820(Ctx_1352E0 *p)
{
    extern void func_0013A4B8();
    s32 di;

    p->f828 = 1;
    p->f1C0 = 0;
    di = func_0012D420();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = 0;
    *(volatile u32 *)0x1000B400 = 0;
    *(volatile u32 *)0x1000D400 = 0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (di) {
        func_0012D470();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000D420 = 0;
    *(volatile u32 *)0x10002010 = 0x40000000;
    func_0013A4B8(0, 0);
}

