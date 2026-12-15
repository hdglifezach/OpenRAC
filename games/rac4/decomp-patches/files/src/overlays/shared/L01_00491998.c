#include "common.h"
#include "vu0.h"

extern void func_L01_00593D50(u8 *, f32, f32, f32);
extern void func_L01_005AE158(u8 *);
extern void func_L00_005F15B8(u8 *);
extern s32 func_L01_005A1B38(u8 *);
extern s32 func_004534D0(u8 *);

struct Unk491998 {
    u8 pad0[0x50];
    vu0_q unk50;
    s32 unk60;
    u8 pad64[0x10];
    s32 unk74;
    u8 pad78[0x28];
    u8 *unkA0[4];
    u8 padB0[0x38F - 0xB0];
    u8 unk38F;
    u8 pad390[0x48A - 0x390];
    u8 unk48A;
    u8 pad48B[0x498 - 0x48B];
    s32 unk498;
    u8 pad49C[0x4B0 - 0x49C];
    s32 unk4B0;
    u8 pad4B4[0x4E0 - 0x4B4];
    vu0_q unk4E0;
};

s32 func_L01_00491998(u8 *arg0) {
    struct Unk491998 *s0 = *(struct Unk491998 **)(arg0 + 0xAC);
    u8 v1;

    s0->unk48A = 0;
    v1 = *(u8 *)(arg0 + 0x20);
    if (v1 == 0xC || v1 == 0xD || v1 == 0xA) {
        return 0;
    }
    s0->unk498 = 0;
    func_L01_00593D50(arg0, 32.0f, -1.0f, 0.0f);
    func_L01_005AE158(arg0);
    func_L00_005F15B8(arg0);
    func_L01_005A1B38(arg0);
    if (s0->unk60 != 0) {
        vu0_q v1_q = s0->unk50;
        s0->unk498 = 1;
        s0->unk4E0 = v1_q;
    } else {
        s32 v0 = s0->unk74;

        if (v0 >= 0) {
            u8 *p = s0->unkA0[v0];

            if (p != NULL) {
                vu0_q v1_q = *(vu0_q *)(p + 0x10);
                s0->unk498 = 1;
                s0->unk4E0 = v1_q;
            }
        }
    }
    if (s0->unk4B0 >= 0) {
        if (func_004534D0((u8 *)&s0->unk4B0) != 0) {
            s0->unk38F = 0;
            s0->unk4B0 = -1;
        }
    }
    return 1;
}
