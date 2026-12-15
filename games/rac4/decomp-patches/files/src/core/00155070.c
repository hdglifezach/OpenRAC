/* cflags: @ee296 @eeas -O2 -G0 */
/* NOTE: hand port (no rac3 C twin): ISR registration (func_00126880(9,func_001550C0,0), 0x10000000=0, 0x10000010=0x282, tail call func_00127668(9)). Retail is @ee296 (SN output was 80 B without the sibling call): compiled with Sony ee-gcc 2.96 on the VPS and assembled with the real ee-as, EXACT there (speedup/vpscheck296.sh); the PC cannot build @ee296 (no WSL), so try_func is not available for it */
#include "common.h"

extern s32 D_0016FC00;
extern s32 func_00126880(s32, void *, s32);
extern s32 func_00127668(s32);
extern void func_001550C0(void);
void func_00155070(void) {
    D_0016FC00 = func_00126880(9, (void *)func_001550C0, 0);
    *(volatile u32 *)0x10000000 = 0;
    *(volatile u32 *)0x10000010 = 0x282;
    func_00127668(9);
}
