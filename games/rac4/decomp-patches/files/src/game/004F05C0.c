#include "common.h"

static __inline__ void CpuSync(void) { __asm__ __volatile__("sync"); }
static __inline__ void CpuEnableInt(void) { __asm__ __volatile__("ei"); }
extern volatile s32 D_00221EF8;
__asm__(".extern D_00221EF8, 16");
extern volatile s32 *D_00221EA8;
extern s32 func_004F05C0(void);

s32 func_004F05C0(void) {
    extern void func_004F2410(volatile s32 *);

    if (D_00221EF8) {
        func_004F2410(D_00221EA8);
        D_00221EF8 = 0;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
