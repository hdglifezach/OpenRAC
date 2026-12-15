#include "common.h"

extern u8 D_00375CD0[];
extern s32 D_00381550[];
extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32);
extern s32 func_L00_0061E468(s32);
extern s32 func_004535A0(void *);
extern f32 func_00453940(f32);
extern f32 func_00453B10(f32, f32);
extern void func_L00_0069D4F0(s32, f32);

void func_L41_0040DD68(s32 arg0) {
    s32 o = arg0 * 12;
    u8 *e = D_00375CD0 + o;

    if (*e != 0) {
        s32 saved = func_00505B20();
        f32 r = 1.0f;
        s32 k;
        func_00505AD8(arg0);
        k = func_L00_0061E468(arg0);
        if (func_004535A0(&D_00375CD0[4] + o) != 0) {
            *e = 0;
        } else {
            f32 s = func_00453940(*(f32 *)(&D_00375CD0[8] + o));
            r = (f32)__builtin_fabsf(s * 0.5f + 0.5f) * 0.9f + 0.1f;
            *(f32 *)(&D_00375CD0[8] + o) = func_00453B10(*(f32 *)(&D_00375CD0[8] + o), 0.5235988f);
        }
        func_L00_0069D4F0(D_00381550[k], r);
        func_00505AD8(saved);
    }
}
