/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division @divpad */
/* NOTE: UYA twin port: rac3 func_L01_0044AE78 (L01 tier A, angle wrap) via port_full.py + hand fixes: file defines rac3's cvtws_asm/cvtsw_asm helpers inline (not in rac4's vu0.h, they would need adding there with evidence), @divpad added and the add and the div on separate source lines so -g's line label gives the two nops before div.s as in retail (first compile SIZE 124/64). */
#include "common.h"

static __inline__ float cvtws_asm(float x) {
    float r;
    __asm__("cvt.w.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static __inline__ float cvtsw_asm(float x) {
    float r;
    __asm__("cvt.s.w %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* wraps an angle into [-pi, pi) */
f32 func_00477680(f32 x) {
    f32 w;
    x = x + 3.1415927f;
    x = x / 6.2831855f;
    w = cvtsw_asm(cvtws_asm(x));
    w = x - w;
    x = w * 6.2831855f;
    return x - 3.1415927f;
}
