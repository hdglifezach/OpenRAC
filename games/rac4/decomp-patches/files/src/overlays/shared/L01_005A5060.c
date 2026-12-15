#include "common.h"

extern u8 *func_0047D4E8(void);

f32 func_L01_005A5060(void) {
    u8 *v1 = func_0047D4E8();

    if (*(u8 *)(v1 + 0x204) != 0) {
        return 200.0f;
    }
    if (*(u8 *)(v1 + 0x203) != 0) {
        return 180.0f;
    }
    if (*(u8 *)(v1 + 0x202) != 0) {
        return 150.0f;
    }
    if (*(u8 *)(v1 + 0x201) != 0) {
        return 120.0f;
    }
    if (*(u8 *)(v1 + 0x200) != 0) {
        return 90.0f;
    }
    if (*(u8 *)(v1 + 0x1FF) != 0) {
        return 70.0f;
    }
    if (*(u8 *)(v1 + 0x1FE) != 0) {
        return 50.0f;
    }
    return 30.0f;
}
