/* cflags: @divpad */
#include "common.h"

extern void func_004571C0(f32 *a, f32 *b, s32 c);
extern void func_00501988(void);
f32 D_002210CC = 0.0f;
f32 D_002210C8 = 0.0f;
f32 D_002210C4 = 0.0f;
f32 D_002210D0 = 0.0f;
f32 D_002210EC = 0.0f;
f32 D_002210F0 = 0.0f;
f32 D_002210D4 = 0.0f;
f32 D_002210D8 = 0.0f;
f32 D_00221100 = 0.0f;
f32 D_00221104 = 0.0f;

/* Sets up the screen scale globals for mode 0 or 1, reads a pair of floats and stores them divided by D_002210D8. */
void func_005019C8(s32 arg0) {
    f32 v[2];

    D_002210CC = 0.0f;
    D_002210C8 = 1.0f;
    D_002210C4 = 1.0f;
    D_002210D0 = 0.0f;
    switch (arg0) {
    case 0:
        D_002210EC = 512.0f;
        D_002210F0 = 416.0f;
        D_002210D4 = D_002210EC;
        D_002210D8 = D_002210F0;
        break;
    case 1:
        D_002210EC = 512.0f;
        D_002210F0 = 448.0f;
        D_002210D4 = D_002210EC;
        D_002210D8 = D_002210F0;
        break;
    }
    func_00501988();
    v[1] = v[0] = 0.0f;
    func_004571C0(&v[0], &v[1], 1);
    D_00221100 = v[0] / D_002210D8;
    D_00221104 = (v[1] + v[0] * 0.5f) / D_002210D8;
}
