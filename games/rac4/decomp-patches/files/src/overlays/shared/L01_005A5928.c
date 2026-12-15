#include "common.h"

extern u8 *func_0047D4E8(void);

f32 func_L01_005A5928(u8 *arg0) {
    u8 *a0 = func_0047D4E8();
    u8 **a1;
    s32 a2;

    if (arg0 == NULL) {
        return 0.0f;
    }
    if ((*(u8 *)(arg0 + 0xBE) & 4) != 0 || *(u8 *)(arg0 + 0x20) == 0xFE || *(u8 *)(arg0 + 0x20) == 0xFD) {
        return 1.0f;
    }
    a1 = (u8 **)(a0 + 0x1D0);
    for (a2 = 0; a2 < 4; a2++, a1++) {
        u8 *v0 = *a1;

        if (v0 != NULL) {
            u8 *obj = *(u8 **)(v0 + 0xAC);
            s32 *v1 = *(s32 **)(obj + 0x6BC);

            if (v1 != NULL && v1[0] == 2 && (u8 *)v1[1] == arg0) {
                return 1.0f - (f32)*(s16 *)(obj + 0x6AE) / (f32)*(s16 *)(obj + 0x6B0);
            }
        }
    }
    return 0.0f;
}
