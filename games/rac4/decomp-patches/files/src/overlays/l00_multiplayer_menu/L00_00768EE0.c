/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin rac3 func (tier D, struct offsets differ); ported via speedup/port_full.py, offsets fixed by hand */
#include "common.h"


__asm__(".extern D_002233A4, 16");

__asm__(".extern D_002233A4, 16");

__asm__(".extern D_002233A4, 16");

__asm__(".extern D_002233A4, 16");

typedef struct E_006CD808 {
    s32 pad0[6];
    s32 f18;
    u8 pad1C[0xCC - 0x1C];
    u8 fCC;
    u8 padCD[3];
} E_006CD808;

typedef s32 (*Cmp_006CD808)(E_006CD808 *, E_006CD808 *);

__asm__(".extern D_002233A4, 16");

__asm__(".extern D_002233A4, 16");

extern void *D_002233A4;

typedef struct {
    u8 pad0[0xA8];
    s8 f14;
    s32 f18;
} S_6CDD90_B;
typedef struct {
    u8 pad0[0x3C];
    S_6CDD90_B *f34;
} S_6CDD90_A;
__asm__(".extern D_002233A4, 16");

/* from rac4-decomp's func_L00_00766C00 */
typedef struct {
    u8 pad0[0x18];
    s32 f18;
} S_6CDD90_C;
void func_L00_00768EE0(S_6CDD90_C *arg0) {
    S_6CDD90_B *p = ((S_6CDD90_A *)D_002233A4)->f34;
    p->f14 = 0;
    p->f18 = arg0->f18;
}
