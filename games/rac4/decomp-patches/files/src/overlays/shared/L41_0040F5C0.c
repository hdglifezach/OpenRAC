#include "common.h"

typedef struct G {
    u8 pad[0x594];
    u8 a[10];
    u8 b[10];
    u8 c[10];
    u8 pad2[2];
    s32 d[10];
} G;

extern G D_0036D600;
extern void *func_L01_006B4FC0(s32, s32, s32, s32);
extern void func_0053CAA8(void *, void *, s32);

void func_L41_0040F5C0(s32 arg0, s32 idx, s32 kind, s32 val) {
    void *h = func_L01_006B4FC0(arg0, 3, 0, 0xFA);

    if (h != 0) {
        u8 b[16];
        s32 i[4];
        i[0] = idx;
        func_0053CAA8(h, i, 4);
        b[0] = kind;
        func_0053CAA8(h, b, 1);
        b[0] = val;
        func_0053CAA8(h, b, 1);
    }
    if (kind == 1) {
        D_0036D600.a[idx] = val;
    } else if (kind == 2) {
        D_0036D600.b[idx] = val;
    } else if (kind == 3) {
        D_0036D600.c[idx] = val;
    }
    D_0036D600.d[idx] = 0;
}
