/* cflags: @ee29 -O2 -G0 */
/* NOTE: hand port (no rac3 C twin): cache-index flush loop over 0x1000 in 0x40 steps, ways 0/1 (index-load-tag, compare the tag with [lo,hi], then index-writeback-invalidate), inline asm for sync/cache/mfc0 $28; i must be s32 (slti); cdtry --no-budget EXACT standalone */
#include "common.h"

static __inline__ u32 CpuTagLo(void) { u32 r; __asm__ __volatile__("mfc0 %0, $28" : "=r"(r)); return r; }
void func_00127390(u32 lo, u32 hi) {
    s32 i;
    for (i = 0; i < 0x1000; i += 0x40) {
        u32 tag;
        __asm__ __volatile__("sync\n\tcache 0x10, 0(%0)\n\tsync" : : "r"(i));
        tag = (CpuTagLo() & 0xFFFFF000) + i;
        if (!(tag < lo) && !(hi < tag)) {
            __asm__ __volatile__("sync\n\tcache 0x14, 0(%0)\n\tsync" : : "r"(i));
        }
        __asm__ __volatile__("sync\n\tcache 0x10, 1(%0)\n\tsync" : : "r"(i));
        tag = (CpuTagLo() & 0xFFFFF000) + i;
        if (!(tag < lo) && !(hi < tag)) {
            __asm__ __volatile__("sync\n\tcache 0x14, 1(%0)\n\tsync" : : "r"(i));
        }
        __asm__ __volatile__("sync");
    }
}
