#include "common.h"

struct Node {
    s32 unk0;
    s32 unk4;
    struct Node *unk8;
    s32 unkC;
    f32 unk10;
    f32 unk14;
    u8 pad18[8];
};

extern struct Node D_00396BD0[0x64];
extern f32 func_004725D8(f32, f32);

void func_L05_00492038(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *a0 = *(u8 **)(arg0 + 0xAC);
    struct Node *v1 = *(struct Node **)(a0 + 0x264);
    struct Node *s0;
    s32 i;

    while (v1 != NULL) {
        if (v1->unk4 == arg1 && v1->unk0 == arg2) {
            return;
        }
        v1 = v1->unk8;
    }

    s0 = D_00396BD0;
    i = 0;
    do {
        if (s0->unk0 == 0) {
            s0->unk8 = *(struct Node **)(a0 + 0x264);
            *(struct Node **)(a0 + 0x264) = s0;
            s0->unk0 = arg1;
            s0->unk4 = arg2;
            s0->unkC = 0;
            s0->unk10 = func_004725D8(0.0f, 1.0f);
            s0->unk14 = func_004725D8(0.0f, 1.0f);
            break;
        }
        i++;
        s0++;
    } while (i < 0x64);
}
