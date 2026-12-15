#include "common.h"

struct S591 {
    f32 unk0;
    s32 unk4;
};

extern s32 D_0021DF64;
extern struct S591 *func_00476690(void);

void func_L01_005917F0(s32 arg0, s32 arg1) {
    f32 f20 = 1.0f;
    struct S591 *v0;

    switch (D_0021DF64) {
    case 0:
    case 1:
        if (arg1 >= 0xB) {
            f20 = 0.5f;
        } else if (arg1 >= 0xA) {
            f20 = 0.6f;
        } else if (arg1 >= 9) {
            f20 = 0.7f;
        } else if (arg1 >= 8) {
            f20 = 0.8f;
        } else if (arg1 >= 6) {
            f20 = 0.9f;
        }
        break;
    case 2:
        if (arg1 >= 0xB) {
            f20 = 0.6f;
        } else if (arg1 >= 0xA) {
            f20 = 0.7f;
        } else if (arg1 >= 9) {
            f20 = 0.7f;
        } else if (arg1 >= 8) {
            f20 = 0.9f;
        } else if (arg1 >= 6) {
            f20 = 0.9f;
        }
        break;
    case 3:
        if (arg1 >= 0xB) {
            f20 = 0.7f;
        } else if (arg1 >= 0xA) {
            f20 = 0.8f;
        } else if (arg1 >= 9) {
            f20 = 0.9f;
        } else if (arg1 >= 8) {
            f20 = 0.9f;
        } else if (arg1 >= 6) {
            f20 = 0.9f;
        }
        break;
    }

    v0 = func_00476690();
    if (v0 != NULL) {
        v0->unk0 *= f20;
        v0->unk4 = (s32)((f32)v0->unk4 * f20);
    }
}
