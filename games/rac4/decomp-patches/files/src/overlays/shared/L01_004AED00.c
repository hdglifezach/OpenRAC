/* cflags: @divpad */
#include "common.h"

extern s32 D_0021DF64;

struct UnkAED00 {
    u8 pad0[0x8C];
    s32 unk8C[4];
    u8 pad9C[4];
    s32 unkA0;
    u8 padA4[4];
    s32 unkA8;
    s32 unkAC;
};

s32 func_L01_004AED00(u8 *arg0) {
    struct UnkAED00 *p = *(struct UnkAED00 **)(arg0 + 0xAC);
    s32 t = (s32)((f32)p->unkA0 * (f32)p->unk8C[D_0021DF64] / 100.0f + 0.5f);

    if (p->unkAC <= 0 && p->unkA8 < t) {
        return 1;
    }
    return 0;
}
