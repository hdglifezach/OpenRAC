#include "common.h"

extern void func_004796C8(void *arg0, f32 *arg1, f32 *arg2, f32 fparg0, f32 fparg1, f32 fparg2);
extern f32 D_0021DDF4;

/* Kicks func_004796C8 for states 0x7E/0x99, then copies +0x520 to the object's +0xF4 when +0x52C is set and +0x4D0 is clear. */
void func_005132F8(char *p) {
    s32 state = *(s32 *)(p + 0x25CC);

    if (state == 0x7E || (state == 0x99 && *(s32 *)(p + 0x25D8) == 0x7E)) {
        func_004796C8(*(void **)(p + 0x2EF0), (f32 *)(p + 0x1C60), (f32 *)(p + 0x1C64), 0.17453292f, D_0021DDF4 * 1.5707964f * *(f32 *)(p + 0x25C4), D_0021DDF4 * 2.0943952f * *(f32 *)(p + 0x25C4));
    }
    if (*(s16 *)(p + 0x52C) != 0 && *(s32 *)(p + 0x4D0) == 0) {
        *(f32 *)(*(char **)(p + 0x2EF0) + 0xF4) = *(f32 *)(p + 0x520);
    }
}
