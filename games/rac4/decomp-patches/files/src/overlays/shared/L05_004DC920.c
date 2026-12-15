/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin port: rac3 func_L39_0053EA08 (L39 tier C) via port_full.py + hand fixes: this field +0x2C -> +0x70, the four sdata ints defined in-file at rac4 gp slots D_00221E08/0C/10/14 (initialised so ps2as makes them gp-relative; real src defines them in data), callees func_L00_00566EF8, func_L00_00566FF8 (an entry inside the 0x1B0-byte func_L00_00566EF8 range) and func_L05_004DCA00 from relocations; first compile was SIZE 57/54. */
#include "common.h"




int D_00221E08 = 0;
int D_00221E0C = 0;
int D_00221E10 = 0;
int D_00221E14 = 0;
extern s32 func_L00_00566EF8(s32, s32);
extern f32 func_L00_00566FF8(void);
extern void func_L05_004DCA00(u8 *, int, f32, int, int, f32, f32, int, u8 *);

/* from rac2-decomp's func_L16_003E70E0 */
void func_L05_004DC920(u8 *a0) {
    func_L05_004DCA00(a0 + 0x10, D_00221E10, *(f32 *)(a0 + 0x70),
                      func_L00_00566EF8(0x5F, 0x6F), D_00221E08, func_L00_00566FF8(),
                      1.0f, 2, a0);
    {
        f32 half = *(f32 *)(a0 + 0x70) * 0.5f;
        func_L05_004DCA00(a0 + 0x10, D_00221E14, half,
                          func_L00_00566EF8(0x6F, 0x7F), D_00221E0C,
                          func_L00_00566FF8(), 1.0f, 2, a0);
    }
}
