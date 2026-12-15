#include "common.h"
#include "vu0.h"

struct S465 {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[0xA];
    s32 *unk1C;
};

extern s32 D_00297680[];
extern u8 *D_00222C18;
extern s32 func_0047BA40(vu0_q, s32);
extern void func_L01_00465C98(s32, vu0_q, f32 *, f32 *);

s32 func_L01_00465D20(u8 *arg0, vu0_q *arg1) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    f32 sp0[4];
    f32 sp10;
    s32 s3;
    s32 i;

    if (*(u8 *)(s0 + 0xC) == 0) {
        return 0;
    }
    if (func_0047BA40(*arg1, *(s32 *)s0) != 0) {
        return 2;
    }

    *(vu0_q *)sp0 = *arg1;
    sp10 = 1048576.0f;
    s3 = 0;
    if (*(s32 *)(s0 + 4) != -1) {
        func_L01_00465C98(D_00297680[*(s32 *)(s0 + 4)], *arg1, sp0, &sp10);
        s3 = 1;
    }
    if (*(s32 *)(s0 + 8) != -1) {
        s32 off = *(s32 *)(s0 + 8) * 0x30 + 0x20;
        struct S465 *s1 = (struct S465 *)(D_00222C18 + off);
        for (i = 0; i < s1->unk10; i++) {
            s3 = 1;
            func_L01_00465C98(D_00297680[s1->unk1C[i]], *arg1, sp0, &sp10);
        }
    }
    if (s3 == 0) {
        return 1;
    }
    *arg1 = *(vu0_q *)sp0;
    return 2;
}
