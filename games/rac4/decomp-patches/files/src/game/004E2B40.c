/* cflags: @divpad */
/* rac3 twin: func_003CF1B0 */
#include "common.h"

extern f32 D_221D10[];
extern f32 D_237470[];
extern s32 D_221D20[];
extern f32 D_003DA170[];
extern void func_00453630(void *, s32);

void func_004E2B40(void) {
    f32 *v = D_221D10;
    f32 s = D_237470[0];
    f32 a, ar1, b, c, r1, r2;
    b = v[1] * s;
    a = v[0] * s;
    r1 = 1.0f / (a - b);
    ar1 = a * r1;
    D_221D20[0] = (s32)(v[0] * 1024.0f);
    D_221D20[1] = (s32)(v[1] * 1024.0f);
    c = v[2] * s;
    D_221D20[2] = (s32)(v[2] * 1024.0f);
    r2 = 1.0f / (b - c);
    func_00453630(D_003DA170, 0x40);
    D_003DA170[13] = b * r2;
    D_003DA170[3] = a;
    D_003DA170[9] = ar1;
    D_003DA170[0] = r1 * 0.5f;
    D_003DA170[1] = -r1;
    D_003DA170[8] = b * r1 * -0.5f;
    D_003DA170[4] = r2 * 0.5f;
    D_003DA170[7] = b;
    D_003DA170[5] = -r2;
    D_003DA170[12] = c * r2 * -0.5f;
}
