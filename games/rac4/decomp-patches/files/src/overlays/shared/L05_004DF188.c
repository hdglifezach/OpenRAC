#include "common.h"

extern void func_0043A118(s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w);
extern void func_004209C0(s32 a, s32 b);
extern void func_0051FDC0(u8 *a, u8 *b, u8 *c, s32 d, s32 e, s32 f, s32 g, s32 h);

/* Clears the +0x268 value and, if +0x270 was set, clears it and notifies func_0043A118; then releases +0x27C and the +0x140 object. */
void func_L05_004DF188(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0xAC);
    u8 *o;

    *(s32 *)(s + 0x268) = 0;
    if (*(s16 *)(s + 0x270) != 0) {
        *(s16 *)(s + 0x270) = 0;
        func_0043A118(*(s32 *)(s + 0x27C), 0, 0, 1.11002934f, 0.005f, 0.2f, *(f32 *)(s + 0x268));
    }
    func_004209C0(*(s32 *)(s + 0x27C), 0);
    o = *(u8 **)(s + 0x140);
    if (o != 0) {
        if (*(s32 *)(o + 0x25D4) != 0x14) {
            func_0051FDC0(o, o + 0xA0, o + 0xB0, *(s32 *)(o + 0x25CC), 0, 1, 0, 1);
        }
        *(s32 *)(s + 0x140) = 0;
    }
}
