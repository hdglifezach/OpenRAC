#include "common.h"

extern s32 func_004F6498();
extern void func_004F8228(void);
extern void func_004F7ED8(void);
extern void func_004F7FD8(void);
extern void func_004F81E0(void);
s32 D_0021DF18 = 0;
s32 D_0021DF0C = 0;
extern s32 D_0021DF10;
s32 D_0021DF14 = 0;
extern s32 D_1DFCF4[];
extern s32 D_0021DEC8;

void func_004F8610(void) {
    s32 spv[4];
    spv[0] = 0x37E000;
    D_0021DF18 = func_004F6498(spv, 0x40000);
    D_0021DF0C = func_004F6498(spv, 0x40000);
    D_0021DF10 = func_004F6498(spv, 0x400);
    D_0021DF14 = D_1DFCF4[0];
    func_004F8228();
    func_004F7ED8();
    func_004F7FD8();
    func_004F81E0();
    D_0021DEC8 |= 4;
}
