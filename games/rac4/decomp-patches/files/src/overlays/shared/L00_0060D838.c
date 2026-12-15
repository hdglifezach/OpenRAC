/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 */
/* NOTE: UYA twin port: rac3 func_L01_00467910 (L01 tier C) via port_full.py + hand fixes: float constants re-based with constfix (0x3C09A028->0x3BE56042, 0x45CCC001->0x45AAA000, 0x3B1D4952->0x3B03126F), rac3's vec_add_ba replaced by an inline vadd.xyz helper written like rac4's vu0_offset_xyz (compiler loads the 'a' operand, retail hoists it above the mul.s); the helper is defined in this file, not in rac4's vu0.h. First compile BYTES 48. */
#include "common.h"

#include "vu0.h"
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) vu0_v4;
static __inline__ void vec_add_ba(void *d, void *a, void *b) {
    vu0_q t;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(t) : "0"(*(vu0_q *)a), "j"(*(vu0_q *)b));
    *(vu0_q *)d = t;
}


void func_L00_0060D838(u8 *self) {
    extern s32 func_L00_005BC9B8(u8 *);
    extern void func_L00_00607960(u8 *);
    f32 *p = (f32 *)(self + 0x20);
    if (p[3] > 0.0f) {
        p[1] += p[3] * 0.00700000022f;
    } else if (p[1] > 0.03f) {
        p[1] += p[3] * 0.00700000022f;
    } else {
        p[1] += p[3] * 0.00700000022f * 0.2f;
        *(f32 *)(self + 0xC) += 5460.0f;
    }
    if (p[1] <= 0.024399999529123306f || func_L00_005BC9B8(self + 0xA)) {
        func_L00_00607960(self);
    } else {
        if (p[1] >= 0.12f) {
            p[3] = -p[3];
            p[1] += p[3] * 0.00700000022f;
        }
        *(f32 *)(self + 0xC) += 5460.0f;
        *(u32 *)(self + 4) = (*(u32 *)(self + 4) & 0xFFFFFFu) | ((s32)(p[1] * 255.0f) << 24);
        p[2] += 0.00200000009f;
        if (p[2] > 1.0f) p[2] -= 1.0f;
        self[8] = (s32)(p[2] * 255.0f);
        vec_add_ba(self + 0x10, self + 0x10, p + 4);
    }
}
