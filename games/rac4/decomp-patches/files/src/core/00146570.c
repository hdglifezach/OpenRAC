/* cflags: @ee29 -O2 -G0 */
/* NOTE: UYA twin port from speedup/ports (earlier COMPILE failed on duplicate externs / dropped static helpers), trimmed with speedup/trim_port.py; cdtry --no-budget EXACT standalone */
#include "common.h"


extern s32 func_00146638();
extern void func_00146570();
extern s32 func_00142290(s32, s32 *);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern char D_00195750[];
typedef struct { u8 pad[0x868]; void *x868; } S_0013A030;
typedef struct { s32 type; s32 pad4; long f8; long f10; } Cb_0013A030;

void func_00146570(void *s) {
    S_0013A030 *p = s;
    Cb_0013A030 cb;
    s32 r;

    ((void (*)(void *, char *))func_00146638)(p, D_00195750);
    cb.type = 2;
    func_00142290((s32)p->x868, (s32 *)&cb);
    *(volatile s32 *)0x10002010 = 0x40000000;   
    cb.type = 3;
    func_00142290((s32)p->x868, (s32 *)&cb);
    r = func_0012D420();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;   
    *(volatile s32 *)0x1000B000 = 0;            
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (r != 0) {
        func_0012D470();
    }
    *(volatile s32 *)0x1000B020 = 0;            
}
