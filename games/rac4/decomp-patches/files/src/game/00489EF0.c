#include "common.h"

typedef struct {
    s32 f0;
    f32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    s32 f1C;
} Obj;

/* Initialises a record: zero fields, f4 = 64.0, fC = 0x800, f19 = 0x1A, f1C = -1. */
void func_00489EF0(Obj *arg0) {
    arg0->f0 = 0;
    arg0->f4 = 64.0f;
    arg0->f8 = 0;
    arg0->fC = 0x800;
    arg0->f10 = 0;
    arg0->f14 = 0;
    arg0->f18 = 0;
    arg0->f19 = 0x1A;
    arg0->f1A = 0;
    arg0->f1C = -1;
}
