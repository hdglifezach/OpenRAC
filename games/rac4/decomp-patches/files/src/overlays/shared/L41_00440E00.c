#include "common.h"

extern f32 func_L41_00440C50(s32 arg0);
typedef struct G {
    u8 pad[0x59E];
    u8 b[10];
} G;

extern G D_0036D600;

void func_L41_00440E00(u8 *arg0, u8 *arg1) {
    u8 *s = *(u8 **)(arg1 + 0xAC);
    s32 t = *(s32 *)(arg0 + 0x2F14);

    if (*(u8 *)(arg0 + 0x266D) != 0) {
        f32 a, b;
        s32 idx;
        *(s32 *)(s + 0x30) = *(s32 *)(arg0 + 0x2F10);
        a = func_L41_00440C50(t);
        idx = *(s32 *)(s + 4);
        if (idx != 10 && D_0036D600.b[idx] == 3) {
            b = 0.5f;
        } else {
            b = 1.0f;
        }
        *(f32 *)(s + 0x28) += a * 0.01f * b;
    }
}
