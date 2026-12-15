/* cflags: -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin port: rac3 func_L01_0046FA88 (L01 tier C) via port_full.py + hand fix: rac3's fabs_asm (abs.s) helper added inline (it is not in rac4's vu0.h; rac3 documents it as the game's fabs), without it the port called an undeclared fabs_asm (first compile BYTES 43). Callees already rac4 names. */
#include "common.h"

static __inline__ f32 fabs_asm(f32 x) {
    f32 r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;

typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;

extern s32 func_L00_005BC9B8(s16 *);
extern void func_L00_00607960(Obj *);
extern f32 func_L00_005BCE18(f32);

void func_L00_00615D50(Obj *o) {
    if (o != 0) {
        Sub *s = &o->sub;
        if (func_L00_005BC9B8((s16 *)&s->base) != 0) {
            func_L00_00607960(o);
        } else {
            f32 ang = (f32)*(s16 *)((u8 *)s + 4) / (f32)*(s16 *)((u8 *)s + 6) * 6.2831855f;
            f32 x;
            s32 c;

            x = (f32)s->a * func_L00_005BCE18(ang);
            c = o->result;
            o->result = (c & 0xFFFFFF) + ((s32)fabs_asm(x) << 24);
        }
    }
}
