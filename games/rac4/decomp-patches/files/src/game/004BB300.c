/* cflags: @divpad -ffast-math */
#include "common.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
extern s32 func_0044B080(f32);
extern s32 func_004534D0(s32 *);
extern s32 func_004A1730(void *);
extern void func_004BB460(void);
extern void func_004BB718(void);
extern void func_004BBAE8(void);
extern void func_004BC5A0(void);
extern void func_004BD128(void);
extern void func_005014B0(s32 *a0);
extern s32 func_00505410(u32 id, f32 amount);
extern s32 func_00505B20(void);
extern s32 D_00221820;
extern u8 D_0030A6F0[];

/* Per-slot update: advances the state at +0, then runs the handlers selected by the flag bits at +4. */
void func_004BB300(s32 *arg0) {
    s32 *p = (s32 *)(D_0030A6F0 + func_00505B20() * 0x534);

    switch (p[0]) {
    case 1:
        func_004BB460();
        func_004BB718();
        break;
    case 0:
        p[0] = 1;
        break;
    case 2:
        if (func_004534D0(p + 2) != 0) {
            func_005014B0(arg0);
        } else {
            f32 t;
            f32 twenty;
            func_0044B080(0.05f);
            twenty = 20.0f;
            t = (f32)p[2] - 10.0f;
            t = t / twenty;
            func_00505410(D_00221820, MAX(MIN(t, 1.0f), 0.0f));
        }
        break;
    }
    if (p[1] & 2) {
        func_004BC5A0();
    }
    if (p[1] & 1) {
        func_004BD128();
    }
    func_004A1730(p + 0x132);
    if (p[1] & 4) {
        func_004BBAE8();
    }
}
