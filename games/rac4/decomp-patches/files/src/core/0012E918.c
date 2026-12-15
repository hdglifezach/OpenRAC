/* cflags: @ee29 -O2 -G0 */
/* from E:/OpenRAC-Deadlocked/OpenRAC/games/rac3/decomp/src\boot_elf\core\125BE8.c */
#include "common.h"


typedef struct Alarm_00125CB8 {
    struct Alarm_00125CB8 *next;
    volatile int id;
    s32 (*handler)(s32, s32, s32, void *);
    void *arg;
} Alarm_00125CB8;
extern Alarm_00125CB8 *D_001ACE00;

s32 func_0012E918(s32 a, s32 b, s32 c, Alarm_00125CB8 *p)
{
    s32 r;

    r = p->handler(((s32)p << 4) | (a & 0xFE) | 1, b, c, p->arg);
    if (r == 0) {
        p->next = D_001ACE00;
        D_001ACE00 = p;
        p->id = 0;
        return -1;
    }
    return r;
}

