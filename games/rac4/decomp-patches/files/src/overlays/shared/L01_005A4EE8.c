#include "common.h"

u8 *func_0047D4E8(void);

f32 func_L01_005A4EE8(s32 arg0) {
    u8 *a0 = func_0047D4E8();
    f32 f1;

    if (*(u8 *)(a0 + arg0 + 0x1F4) == 0) {
        return 0.0f;
    }

    f1 = 1.0f;
    if (*(u8 *)(a0 + 0x204) != 0) {
        f1 = 8.0f;
    } else if (*(u8 *)(a0 + 0x203) != 0) {
        f1 = 7.0f;
    } else if (*(u8 *)(a0 + 0x202) != 0) {
        f1 = 6.0f;
    } else if (*(u8 *)(a0 + 0x201) != 0) {
        f1 = 5.0f;
    } else if (*(u8 *)(a0 + 0x200) != 0) {
        f1 = 4.0f;
    } else if (*(u8 *)(a0 + 0x1FF) != 0) {
        f1 = 3.0f;
    } else if (*(u8 *)(a0 + 0x1FE) != 0) {
        f1 = 2.0f;
    }

    if (arg0 == 1) {
        return f1;
    } else if (arg0 == 3) {
        return f1 * 3.0f;
    } else if (arg0 == 2) {
        return f1 * 5.0f;
    } else if (arg0 == 4) {
        return f1 * 5.0f;
    } else if (arg0 == 5) {
        return f1 * 10.0f;
    }

    return 0.0f;
}
