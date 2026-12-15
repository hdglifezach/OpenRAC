#include "common.h"

typedef struct { u8 pad[0xB0]; s32 wB0; } S_004EF608;
extern void *D_00221EBC;
extern void *D_00221EA8;
extern void *D_00221EE8;
extern S_004EF608 *D_00221ED4;
extern void *D_00221ED8;
extern void *D_00221ED0;
extern void func_001599A8(void);
extern s32 func_004F0990();
extern s32 func_004F22C0();
extern void func_001269F0(void *);
extern void func_001269B0(void *);
extern void func_001268D0(s32, s32);
extern void func_00139940(void *);
extern s32 func_004F1C58();
extern s32 func_004EF768();
extern s32 func_004F0A88();
extern s32 func_001276D0();
void func_004EF608(void) {
    ((void (*)(void *))func_004F0990)(D_00221EBC);
    ((void (*)(void *))func_004F22C0)(D_00221EA8);
    func_001269F0(D_00221EE8);
    func_001269B0(D_00221EE8);
    ((s32 (*)(s32))func_001276D0)(2);
    func_001268D0(2, D_00221ED4->wB0);
    func_00139940(func_001599A8);
    ((void (*)(void *))func_004F1C58)(D_00221ED4);
    ((void (*)(void *))func_004EF768)(D_00221ED8);
    ((void (*)(void *))func_004F0A88)(D_00221ED0);
    *(u32 *)0x1000E000 &= ~2;
}
