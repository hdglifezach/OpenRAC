/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C5260 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


typedef struct S_004C4F48B { s32 pad[0x28]; void *fA0; } S_004C4F48B;

typedef struct S_004C4F48 {
    s32 pad0[0x21];
    void *f84;
    s32 pad1[0x15];
    S_004C4F48B *fDC;
} S_004C4F48;

typedef struct {
    char _p0[0x48];
    s32 f48;
    char _p4C[0x54 - 0x4C];
    s32 f54;
} S_004C5260_B;
typedef struct {
    char _p0[0x50];
    S_004C5260_B *f50;
} S_004C5260;

struct S_004C52B0;
extern s32 func_L39_004C52B0(struct S_004C52B0 *, u8 *, s32);

s32 func_L00_00501060(S_004C5260 *s, u8 *buf, s32 n) {
    s32 r = func_L39_004C52B0((struct S_004C52B0 *)s, buf, n);

    if (r > 0) {
        s->f50->f48 += r;
        s->f50->f54 -= r;
    }
    return r;
}
