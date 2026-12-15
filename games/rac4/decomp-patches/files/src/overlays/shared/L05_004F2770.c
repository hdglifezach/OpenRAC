/* cflags: @divpad */
#include "common.h"

extern f32 func_00453B10(f32 a, f32 b);
extern f32 func_00453B58(f32 to, f32 from);
extern f32 func_004756D0(f32 a, f32 b, f32 t);
extern void func_L05_004F26A0(u8 *arg0);

/* Eases +0x464 and +0x468 toward +0x458 / +0x45C and +0x460 toward +0x454 by 1 / (s16 at +0x46C), then runs func_L05_004F26A0. */
void func_L05_004F2770(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0xAC);
    f32 k = 1.0f;
    f32 d;

    d = (f32)*(s16 *)(s + 0x46C);
    k = k / d;
    *(f32 *)(s + 0x464) = func_00453B10(*(f32 *)(s + 0x464), func_00453B58(*(f32 *)(s + 0x458), *(f32 *)(s + 0x464)) * k);
    *(f32 *)(s + 0x468) = func_00453B10(*(f32 *)(s + 0x468), func_00453B58(*(f32 *)(s + 0x45C), *(f32 *)(s + 0x468)) * k);
    *(f32 *)(s + 0x460) = func_004756D0(*(f32 *)(s + 0x460), *(f32 *)(s + 0x454), k);
    func_L05_004F26A0(arg0);
}
