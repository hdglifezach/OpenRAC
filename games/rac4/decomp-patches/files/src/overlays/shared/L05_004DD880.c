#include "common.h"

typedef struct {
    u8 p0[0x20];
    f32 f20;
    s32 p24;
    s32 w28;
    s32 w2C;
    f32 f30;
    s32 p34;
    s32 w38;
    s32 p3C;
    f32 f40;
    s32 p44;
    s32 w48;
    u8 rest[0x470 - 0x4C];
} E;

extern void func_004E1F90(s32, s32, u8 *);
extern void func_00438C90(s32, s32);
extern E D_0022D1C0[];

#define IDX() (*(s32 (**)(u8 *))(*(u8 **)(s0 + 0x14) + 0x4C))(s0)

void func_L05_004DD880(u8 *arg0) {
    u8 *s0;
    E *e;

    s0 = *(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0xAC) + 0x278) + 0x2B8);
    if (s0 != 0) {
        if (s0[0x266D] != 0) {
            func_00438C90(0x12, *(s32 *)(s0 + 0x2F00));
            e = &D_0022D1C0[IDX()]; e->f20 = 0.3f;
            e = &D_0022D1C0[IDX()]; e->w28 = 0x18;
            e = &D_0022D1C0[IDX()]; e->w2C = 0;
            e = &D_0022D1C0[IDX()]; e->f30 = 0.1f;
            e = &D_0022D1C0[IDX()]; e->w38 = 0x18;
            e = &D_0022D1C0[IDX()]; e->w2C = 0;
            e = &D_0022D1C0[IDX()]; e->f40 = 0.01f;
            e = &D_0022D1C0[IDX()]; e->w48 = 0x18;
            e = &D_0022D1C0[IDX()]; e->w2C = 0;
        }
    }
    func_004E1F90(5, 0, arg0);
}
