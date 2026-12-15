/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C4E68 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


typedef struct S_004C4B30 S_004C4B30;

typedef struct {
    char _p0[0x2C];
    s32 (*f2C)(S_004C4B30 *);
} V_004C4B30;

struct S_004C4B30 {
    char _p0[0x8];
    V_004C4B30 *f8;
    char _pC[0x20 - 0xC];
    s32 (*f20)(S_004C4B30 *);
};

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

typedef struct S_004C4BD0 {
    char _p0[0x20];
    void (*f20)(void);
    s32 f24;
    s32 _p28;
    s32 f2C;
    s32 f30;
} S_004C4BD0;

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

typedef struct E_004C4CA8 E_004C4CA8;

struct E_004C4CA8 {
    E_004C4CA8 *f0;
    E_004C4CA8 *f4;
    E_004C4CA8 *f8;
};

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

extern void *func_L00_00516DC0(void *);

typedef struct {
    char _p0[0x10];
    void *f10;
    void *f14;
} S_004C4E68;

extern void *func_L00_00516DC0(void *);
extern void func_L00_005168B0(void *);

void func_L00_00500C68(void *arg0) {
    S_004C4E68 *s = arg0;
    void *r;

    if (s->f14 != 0) {
        if (s->f14 == s->f10) {
            r = func_L00_00516DC0(s->f14);
            if (r != 0) {
                s->f10 = r;
            }
        }
        func_L00_005168B0(s->f14);
        s->f14 = 0;
    }
}
