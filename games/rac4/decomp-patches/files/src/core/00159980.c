/* cflags: -O2 -G8 */
/* NOTE: rac4 listing starts with a 0xCDCDCDCD link-pad word; function proper is +4. Verified with speedup/cdtry.py */
#include "common.h"


/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */



















extern s32 D_001D4DAC;
extern s32 D_001D4DB4;
extern s32 D_001D4DB8;
extern s32 D_1D4980;
extern s32 D_1D4990_0013CD28;
extern u8 D_1D49BF;
extern s32 func_0012BA20(void);
extern s32 func_0013CDF0(s32);
extern void func_0011F698(void *, void *);
extern s32 func_0013C578();

__asm__(".extern D_1D4980_0013CD28, 16");

__asm__(".extern D_001D4990_0013CD28, 16");

__asm__(".extern D_1D49BF, 16");


extern s32 D_001D4DAC;
extern s32 D_001D4DB8;
extern s32 D_1D4980;
extern u8 D_1D49BF;
extern s32 func_0012B098();
extern void func_0011F7C8(void *, void *);
extern s32 func_0013B620(void);






/* PAL candidate for func_0013CEF8 (boot_elf, src/boot_elf/core/13C8D0.c).
   Retail reaches D_1D4990 with one lui/lw pair in one register; the plain
   name is an unsized array, which gcc splits over two registers and lets it
   fall into a branch delay slot.  A constant address keeps gcc's pair
   together (one register, one dependency), as retail has it. */

















































s32 func_00159980(s32 a) {
    return a * 0x5F4 / 0x2E5;
}
