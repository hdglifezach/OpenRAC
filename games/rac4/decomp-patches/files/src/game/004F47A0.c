#include "common.h"

typedef int u128_004F47A0 __attribute__((mode(TI)));
typedef struct { u8 p0[0x78]; s32 idx; u8 p1[0x18]; u8 *tab; } S_004F47A0;
extern S_004F47A0 D_237000;
extern f32 D_2372F0[];
typedef struct { u128_004F47A0 q; u8 p1[0x10]; f32 m[3][4]; } D_004F47A0;
extern u8 D_229BC0[];
extern void func_00447BA8();
extern void func_0013C478(f32 *);
extern void func_0013C5C0(f32 *, f32 *, f32);
extern void func_0013C668(f32 *, f32 *, f32);
extern void func_0013C518(f32 *, f32 *, f32);

s32 func_004F47A0(void) {
    f32 m[16];
    D_004F47A0 *d;
    S_004F47A0 *s = &D_237000;
    u8 *p = s->tab + s->idx * 32;
    f32 *q = (f32 *)(p + 0x10);
    s32 flag = p[0xC] != 0;
    D_2372F0[0] = q[3];
    func_00447BA8();
    *(u128_004F47A0 *)D_229BC0 = *(u128_004F47A0 *)p;
    func_0013C478(m);
    func_0013C5C0(m, m, *(f32 *)(p + 0x10));
    func_0013C668(m, m, q[1]);
    func_0013C518(m, m, q[2]);
    d = (D_004F47A0 *)D_229BC0;
    d->m[0][0] = -m[8];
    d->m[1][0] = -m[0];
    d->m[2][0] = m[4];
    d->m[0][1] = -m[9];
    d->m[1][1] = -m[1];
    d->m[2][1] = m[5];
    d->m[0][2] = -m[10];
    d->m[1][2] = -m[2];
    d->m[2][2] = m[6];
    return flag;
}
