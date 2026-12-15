/* cflags: @ee29 @eeas -O2 -G0 */
/* NOTE: UYA twin func_001204C0, port trimmed by speedup/trim_port.py (harness duplicate-extern COMPILE failure); @eeas verified with the real ee-as on the VPS (vpscheck.sh) and eeas_win cdtry */
#include "common.h"


extern u8 D_001A5CC0[];
typedef struct {
    volatile s32 f0;
    volatile s32 f4;
    volatile s32 f8;
    volatile s32 fC;
    s32 f10;
    s32 f14;
    void *f18;
} S_1204C0;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 f6;
    u8 f7;
    u32 f8;
} R_1204C0;
extern S_1204C0 D_001A5C90;
extern u8 D_001A5E00[];

s32 func_00128250(void)
{
    extern void func_00126E20(s32);
    extern s32 func_00127C70(u16, s32, s32);
    extern void func_00127E70();
    extern void *func_00127DC8(s32);
    S_1204C0 *state = &D_001A5C90;
    R_1204C0 *p;
    R_1204C0 *q;

    func_00126E20(0);
    state->f0 = func_00127C70(0x210, (s32)state, (s32)func_00127E70);
    if (state->f0 < 0) {
        return 0;
    }
    state->fC = 0;
    state->f4 = 0;
    state->f8 = 0;
    q = (R_1204C0 *)((u32)D_001A5E00 | 0x20000000);
    p = (R_1204C0 *)((u32)D_001A5CC0 | 0x20000000);
    state->f14 = (s32)q;
    state->f10 = (s32)p;
    p->f4 = 0x210;
    p->f6 = 0x45;
    p->f7 = 0x48;
    p->f2 = 0;
    p->f8 = 0;
    state->f18 = func_00127DC8(0x100);
    return 1;
}
