#include "common.h"

__asm__(".extern D_0021DE6C, 16");
__asm__(".extern D_21DAA8, 16");
__asm__(".extern D_21DAAC, 16");

typedef union {
    u8 b[8];
    unsigned long q;
    struct { u32 a : 1; } f;
    u16 h[4];
} Cfg_157B30;

typedef struct {
    u8 pad0[8];
    s32 x8;
    s32 xC;
    s32 x10;
    u8 pad14[0xB3 - 0x14];
    u8 xB3;
    u8 padB4[0xBD - 0xB4];
    u8 xBD;
} S_171D38;

extern S_171D38 D_00171D38;
extern s32 D_0021DE6C;
extern s32 D_21DAA8;
extern s32 D_21DAAC;

void func_00157B30(char *str) {
    Cfg_157B30 cfg;
    u8 *s = (u8 *)str;
    u8 *d = cfg.b;
    s32 hi, lo;
    s32 f1, f25, f2, f3, f14;
    while (*s != 0) {
        hi = -1;
        lo = -1;
        if (*s >= '0' && *s <= '9') {
            hi = *s - '0';
        } else if (*s >= 'A' && *s <= 'F') {
            hi = *s - 'A' + 10;
        }
        if (s[1] >= '0' && s[1] <= '9') {
            lo = s[1] - '0';
        } else if (s[1] >= 'A' && s[1] <= 'F') {
            lo = s[1] - 'A' + 10;
        }
        s += 2;
        *d++ = (hi << 4) + lo;
    }
    f1 = (s32)(cfg.q >> 1);
    f2 = (s32)(cfg.q >> 2);
    f3 = (s32)(cfg.q >> 3);
    f14 = (s32)(cfg.q >> 14);
    f25 = (s32)(cfg.q >> 25);
    D_0021DE6C = f1 & 1;
    D_00171D38.xB3 = cfg.f.a;
    D_00171D38.x8 = f2 & 1;
    D_00171D38.xC = f3 & 0x7FF;
    D_00171D38.x10 = f14 & 0x7FF;
    D_00171D38.xBD = f25 & 7;
    D_21DAA8 = cfg.h[2];
    D_21DAAC = cfg.h[3];
}
