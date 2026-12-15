/* cflags: @ee29 -O2 -G0 */
/* NOTE: hand port (no rac3 C twin): EI-guarded wrapper (mfc0 Status & 0x10000 -> func_0012D420 / callee / sync / func_0012D470); 'en = CpuStatus(); en &= 0x10000;' is the form that gets s0=en; cdtry --no-budget EXACT standalone */
#include "common.h"

static __inline__ u32 CpuStatus(void) { u32 r; __asm__ __volatile__("mfc0 %0, $12" : "=r"(r)); return r; }
static __inline__ void CpuSync(void) { __asm__ __volatile__("sync"); }
extern s32 func_0012D420(void);
extern void func_0012D470(void);
extern s32 func_00126900(s32);
s32 func_00127738(s32 a) {
    s32 r;
    u32 en;
    en = CpuStatus();
    en &= 0x10000;
    if (en) {
        func_0012D420();
    }
    r = func_00126900(a);
    CpuSync();
    if (en) {
        func_0012D470();
    }
    return r;
}
