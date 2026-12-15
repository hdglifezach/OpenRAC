/* cflags: -O2 -G0 -Wa,-mcpu=r5900 */
/* NOTE: plain SN with -Wa,-mcpu=r5900 (sync.p); needs the tools/ps2eeas_nops.py patch reorder_dep_branch() (OG worker 2026-12-14), the stock tool refuses this poll loop. Same wait loop as func_00147708. */
#include "common.h"

static __inline__ void CpuSync(void) { __asm__ __volatile__("sync"); }
static __inline__ void CpuSyncP(void) { __asm__ __volatile__("sync.p"); }

void func_001476A0(u32 addr) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x10008000 & 0x100) {
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = addr & 0x0FFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
}
