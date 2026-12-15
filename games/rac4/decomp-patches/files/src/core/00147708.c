/* cflags: -O2 -G0 -Wa,-mcpu=r5900 */
/* NOTE: plain SN (not @ee29): the retail 2-nop poll loop is SN GNU as's short-loop pad (rac3 twin func_00120580 style, but SN output). Needs the tools/ps2eeas_nops.py patch reorder_dep_branch() (OG worker 2026-12-14; the stock tool refuses with "GNU as pads this branch more than ps2eeas did"). Verified try_func-equivalent cdtry --no-budget standalone. */
#include "common.h"

static __inline__ void CpuSync(void) { __asm__ __volatile__("sync"); }
static __inline__ void CpuSyncP(void) { __asm__ __volatile__("sync.p"); }

void func_00147708(void) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x10008000 & 0x100) {
    }
}
