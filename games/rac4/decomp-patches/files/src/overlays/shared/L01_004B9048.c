#include "common.h"

extern s32 func_L01_004B8360(void);
extern s32 func_L01_004B8F68(u8 *);

f32 func_L01_004B9048(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    if (func_L01_004B8360() != 0) {
        return 1.0f;
    }
    if (func_L01_004B8F68(arg0) != 0) {
        return 0.0f;
    }
    if (*(s32 *)(s1 + 0x284) != 0) {
        return 1.0f - *(f32 *)(s1 + 0x280) / (f32)*(s32 *)(s1 + 0x284);
    }
    return 1.0f;
}
