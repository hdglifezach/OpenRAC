/* cflags: @ee29 -O2 -G0 */
/* NOTE: hand port (no rac3 C twin): EI-guarded cache-flush wrapper, same shape as func_00127600; cdtry --no-budget EXACT standalone */
#include "common.h"

static __inline__ u32 CpuStatus(void) { u32 r; __asm__ __volatile__("mfc0 %0, $12" : "=r"(r)); return r; }
extern s32 func_0012D420(void);
extern void func_0012D470(void);
extern void func_001274C0(u32, u32);
void func_00127568(u32 a, u32 b) {
    u32 en;
    en = CpuStatus();
    en &= 0x10000;
    if (en) {
        func_0012D420();
    }
    func_001274C0(a & 0xFFFFFFC0, b & 0xFFFFFFC0);
    if (en) {
        func_0012D470();
    }
}
