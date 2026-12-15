/* cflags: @ee29 -O2 -G0 */
/* from E:/OpenRAC-Deadlocked/OpenRAC/games/rac3/decomp/src\boot_elf\core\13AD58.c */
#include "common.h"


extern void func_0013ACC8(void *, s32);
void func_00155A98(void *a) {
    s32 x = func_00155670();
    s32 k = func_001556C8();
    func_0013ACC8(a, x - 0x21C + k * 0x3C);
}

