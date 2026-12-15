/* cflags: @divpad -ffast-math */
#include "common.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
extern void func_004E2B40(void);
extern f32 D_002372F0[];
extern f32 D_00221D0C;
extern f32 D_00221D10[];

/* Scales the D_00221D0C-based vector by 0.62 / D_002372F0 (clamped to 1..4, or 1 if arg0), then calls func_004E2B40. */
void func_004E2C88(s32 arg0) {
    f32 s, c, x, y, z;
    s = 0.62f / D_002372F0[0];
    s = MIN(MAX(s, 1.0f), 4.0f);
    if (arg0 != 0) s = 1.0f;
    c = D_00221D0C;
    x = c * 4.0f;
    y = c * 6.0f;
    z = c + c;
    D_00221D10[1] = x * s;
    D_00221D10[0] = y * s;
    D_00221D10[2] = z * s;
    func_004E2B40();
}
