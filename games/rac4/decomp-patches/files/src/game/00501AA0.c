/* cflags: @divpad */
#include "common.h"

extern void func_00501988(void);
extern s32 D_001D3F40[];
f32 D_002210C4 = 0.0f;
f32 D_002210C8 = 0.0f;
f32 D_002210D4 = 0.0f;
f32 D_002210D8 = 0.0f;
f32 D_002210DC = 0.0f;
f32 D_002210E0 = 0.0f;
f32 D_002210E4 = 0.0f;
f32 D_002210E8 = 0.0f;

/* Converts the two ints at D_001D3F40 to floats, stores them and their scaled ratios, then calls func_00501988. */
void func_00501AA0(void) {
    f32 a = (f32)D_001D3F40[0];
    f32 b = (f32)D_001D3F40[1];
    D_002210D4 = a;
    D_002210D8 = b;
    D_002210E4 = a / D_002210DC * D_002210C4;
    D_002210E8 = b / D_002210E0 * D_002210C8;
    func_00501988();
}
