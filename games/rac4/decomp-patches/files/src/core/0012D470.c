/* cflags: -O2 -G8 -Wa,-mcpu=r5900 */
/* NOTE: hand port (no rac3 C twin): libkernel EnableIntr-style (mfc0 Status & EIE, ei, return old state); plain SN with -Wa,-mcpu=r5900; cdtry --no-budget EXACT standalone */
#include "common.h"

static __inline__ u32 CpuStatus(void) { u32 r; __asm__ __volatile__("mfc0 %0, $12" : "=r"(r)); return r; }
static __inline__ void CpuEnableInt(void) { __asm__ __volatile__("ei"); }
s32 func_0012D470(void) {
    u32 st = CpuStatus() & 0x10000;
    CpuEnableInt();
    return st != 0;
}
