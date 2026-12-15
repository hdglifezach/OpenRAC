/* cflags: @divpad */
#include "common.h"

extern f32 func_00475710(f32, f32, f32);
extern s32 func_00497768(s32 *pending, s32 *level, s32 max_level);
extern void func_0049DF30(s32 param_a, s32 param_b, s32 source);
extern void func_0049DFA8(s32 mode, s32 index);
extern void func_0049DFF8(s32 player, s32 index);
extern s32 func_00505410(u32 id, f32 amount);
extern s32 func_00505B20(void);
extern s32 D_0021EDD4;
extern u8 D_00307B58[];
extern u8 D_00307C3C[];

/* Mode-1 per-slot update: steps the slot's level counter, plays its sound at level/25 and updates the slot's state. */
void func_004A4BC0(void) {
    s32 slot;
    s32 r;
    s32 *level;
    f32 t;

    if (D_0021EDD4 == 1) {
        slot = func_00505B20();
        r = func_00497768((s32 *)(D_00307C3C + slot * 0xEC), (s32 *)(D_00307C3C + slot * 0xEC + 4), 0x19);
        level = (s32 *)(D_00307C3C + slot * 0xEC + 4);
        if (r == 1) {
            func_0049DF30(slot, 0, 0xE000C);
        }
        t = (f32)*level;
        t = t / 25.0f;
        func_00505410(0xE000C, func_00475710(t, 0.8f, 1.0f));
        if (t > 0.0f) {
            func_0049DFA8(slot, 0);
        } else {
            func_0049DFF8(slot, 0);
        }
        if (r == 2) {
            *(s32 *)(D_00307B58 + slot * 0xEC) &= ~0x10;
        }
    }
}
