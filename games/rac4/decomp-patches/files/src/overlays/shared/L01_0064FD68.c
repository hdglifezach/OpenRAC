#include "common.h"

struct D171B40 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
};

extern struct D171B40 D_00171B40;
extern u8 *func_0054A9B0(void);
extern void func_L01_006C1388(u8 *);

void func_L01_0064FD68(void) {
    u8 *s0 = func_0054A9B0();

    func_L01_006C1388(s0 + 0x28);
    if (*(s32 *)(s0 + 0x24) != 0) {
        D_00171B40.unk0 += (s32)((f32)*(s32 *)(s0 + 0x24) * 0.01f) * 100;
    }
    if (*(s32 *)(s0 + 0x20) != 0) {
        D_00171B40.unk8 += *(s32 *)(s0 + 0x20);
    }
}
