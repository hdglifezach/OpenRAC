/* cflags: @ee29 -O2 -G0 */
/* NOTE: hand port (no rac3 C twin): sbrk-style bump allocator (DI loop, D_0016468C += n checked against func_00126B80(), errno=12, EI); di and sync.p must be two separate asm statements (the compiler counts each asm as one insn for loop padding), en = CpuStatus(); en &= 0x10000 form; cdtry --no-budget EXACT standalone */
#include "common.h"

static __inline__ u32 CpuStatus(void) { u32 r; __asm__ __volatile__("mfc0 %0, $12" : "=r"(r)); return r; }
static __inline__ void CpuDisableInt(void) { __asm__ __volatile__("di"); __asm__ __volatile__("sync.p"); }
static __inline__ void CpuEnableInt(void) { __asm__ __volatile__("ei"); }
extern u32 D_0016468C;
extern u32 func_00126B80(void);
extern s32 *func_0011A1A0(void);
u32 func_00127298(s32 n) {
    u32 en;
    u32 nb;
    u32 old;
    en = CpuStatus();
    en &= 0x10000;
    if (en) {
        do {
            CpuDisableInt();
        } while (CpuStatus() & 0x10000);
    }
    nb = D_0016468C + n;
    if (func_00126B80() < nb) {
        *func_0011A1A0() = 12;
        if (en) {
            CpuEnableInt();
        }
        return 0xFFFFFFFF;
    }
    old = D_0016468C;
    D_0016468C = nb;
    if (en) {
        CpuEnableInt();
    }
    return old;
}
