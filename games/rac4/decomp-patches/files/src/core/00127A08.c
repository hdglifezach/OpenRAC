/* cflags: @ee29 -O2 -G0 */
/* NOTE: hand port (no rac3 C twin): thread/handler start (EIE check -> 0x80008008, semaphore-like param block on the stack, func_00126BA0 create, func_0012E848/E978 register callback func_00127C48, errors 0x80008003); first try cdtry --no-budget EXACT standalone */
#include "common.h"

static __inline__ u32 CpuStatus(void) { u32 r; __asm__ __volatile__("mfc0 %0, $12" : "=r"(r)); return r; }
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Param_127A08;
extern u8 D_00192D90[];
extern s32 func_00126BA0(void *);
extern s32 func_00126BB0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_0012E848(s32, s32);
extern s32 func_0012E978(s32, void *, s32);
extern void func_00127C48(void);
s32 func_00127A08(s32 arg) {
    Param_127A08 p;
    s32 h;
    s32 r;
    if ((CpuStatus() & 0x10000) == 0) {
        return 0x80008008;
    }
    p.f4 = 1;
    p.f14 = (s32)D_00192D90;
    p.f8 = 0;
    h = func_00126BA0(&p);
    if (h < 0) {
        return 0x80008003;
    }
    r = func_0012E978(func_0012E848(0, arg), (void *)func_00127C48, h);
    if (r < 0) {
        func_00126BB0(h);
        return r;
    }
    func_00126BE0(h);
    func_00126BB0(h);
    return 0;
}
