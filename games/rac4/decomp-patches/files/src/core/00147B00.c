/* cflags: -O2 -G0 -Wa,-mcpu=r5900 */
/* NOTE: plain SN with -Wa,-mcpu=r5900 (sync.p); needs the tools/ps2eeas_nops.py patch reorder_dep_branch() (OG worker 2026-12-14). Same DMA-wait idiom as func_001476A0, channel 0x1000D400. */
#include "common.h"

static __inline__ void CpuSync(void) { __asm__ __volatile__("sync"); }
static __inline__ void CpuSyncP(void) { __asm__ __volatile__("sync.p"); }

void func_00147B00(u32 src, u32 dst, s32 n) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x1000D400 & 0x100) {
    }
    *(volatile u32 *)0x1000D410 = src;
    *(volatile u32 *)0x1000D480 = dst;
    *(volatile u32 *)0x1000D420 = n >> 4;
    *(volatile u32 *)0x1000D400 = 0x101;
}
