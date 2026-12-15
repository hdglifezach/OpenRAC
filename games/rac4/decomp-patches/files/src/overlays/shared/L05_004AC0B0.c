#include "common.h"

extern u8 *func_0047BBD8(u8 *arg0);
extern u8 *D_00222B14;
extern u8 *D_00222B30;

/* Marks arg0 (+0x30 = 0xFF), then for every 0x100-byte entry from D_00222B14 up to D_00222B30 that is not type 0x268B and has a func_0047BBD8 result, sets that result's two floats to 48 and the entry's +0x32 to 0x80. */
void func_L05_004AC0B0(u8 *arg0) {
    u8 *p;
    u8 *q;

    *(u8 *)(arg0 + 0x30) = 0xFF;
    for (p = D_00222B14; p < D_00222B30; p += 0x100) {
        if (*(s16 *)(p + 0xBC) != 0x268B) {
            q = func_0047BBD8(p);
            if (q != 0) {
                *(f32 *)(q + 0x38) = 48.0f;
                *(f32 *)(q + 0x34) = 48.0f;
                *(s16 *)(p + 0x32) = 0x80;
            }
        }
    }
}
