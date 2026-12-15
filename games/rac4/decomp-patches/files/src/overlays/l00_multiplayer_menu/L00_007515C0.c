/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin port: rac3 func_L39_006B6158 (L39 tier A) via port_full.py; rac3 struct offsets re-based to rac4's (this +0x2A8..0x2F0 -> 0x260..0x294, list object +0x3B4/0x424 -> 0x3D0/0x440, owner f38 -> f3C), names from relocations; first compile was BYTES 37. */
#include "common.h"


typedef struct O_006B5498 O_006B5498;

typedef struct V_006B5498 {
    u8 pad0[0x1C];
    void (*f1C)(O_006B5498 *, s32, s32);
    void (*f20)(O_006B5498 *, s32, s32);
    u8 pad24[0xB4 - 0x24];
    void (*fB4)(O_006B5498 *);
    void (*fB8)(O_006B5498 *, char *);
} V_006B5498;

struct O_006B5498 {
    u8 pad0[0x60];
    V_006B5498 *vt;
};

struct G_006B5F20;

__asm__(".extern D_002233A4, 16");

__asm__(".extern D_001E1B28_sda, 8");

__asm__(".extern D_001DD930_sda, 8");

typedef struct O_006B5D00 O_006B5D00;

typedef struct V_006B5D00 {
    u8 pad0[0x20];
    void (*f20)(O_006B5D00 *, s32, s32);
} V_006B5D00;

struct O_006B5D00 {
    u8 pad0[0x60];
    V_006B5D00 *vt;
};

__asm__(".extern D_002233A4, 16");

typedef struct E_006B5F20 {
    u8 pad0[0x1C];
    s32 f1C;
} E_006B5F20;

typedef struct I_006B5F20 {
    s32 f0;
    s32 count;
    E_006B5F20 **arr;
} I_006B5F20;

typedef struct L_006B5F20 {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    u8 f8;
    u8 pad9[7];
    s32 f10;
    u8 pad14[0x14];
    I_006B5F20 items[1];
} L_006B5F20;

typedef struct G_006B5F20 {
    u8 pad0[0x30];
    s32 *f30;
    u8 pad34[0xC];
    L_006B5F20 *f40;
} G_006B5F20;

typedef struct O_006B5F20 O_006B5F20;

typedef struct V_006B5F20 {
    u8 pad0[0x20];
    void (*f20)(O_006B5F20 *, s32, s32);
} V_006B5F20;

struct O_006B5F20 {
    u8 pad0[0x60];
    V_006B5F20 *vt;
};

__asm__(".extern D_002233A4, 16");

typedef struct E_006B6158 {
    u8 pad0[0x1C];
    s32 f1C;
} E_006B6158;

typedef struct I_006B6158 {
    s32 f0;
    s32 count;
    E_006B6158 **arr;
} I_006B6158;

typedef struct M_006B6158 {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    u8 f8;
    u8 pad9[7];
    s32 f10;
    u8 pad14[4];
    I_006B6158 items[1];
} M_006B6158;

typedef struct L_006B6158 {
    s32 f0;
    u8 pad4[0x3D0 - 4];
    M_006B6158 a;
    u8 pad3D8[0x440 - 0x3F4];
    M_006B6158 b;
} L_006B6158;

typedef struct G_006B6158 {
    u8 pad0[0x3C];
    L_006B6158 *f38;
} G_006B6158;

typedef struct B_006B6158 {
    u8 v;
} B_006B6158;

typedef struct T_006B6158 {
    u8 pad0[0x260];
    s32 f2A8;
    u8 pad264[0x27E - 0x264];
    u8 f2D8;
    u8 pad27F[0x28C - 0x27F];
    u8 f2E8;
    u8 pad28D;
    u8 f2EA;
    u8 f2EB;
    s32 f2EC;
    s32 f2F0;
} T_006B6158;

struct G_006B5F20;
__asm__(".extern D_002233A4, 16");
extern struct G_006B5F20 *D_002233A4;
extern void func_L00_0076A658(L_006B6158 *);
extern void func_L00_007698F0(L_006B6158 *);

void func_L00_007515C0(T_006B6158 *this) {
    L_006B6158 *l = ((G_006B6158 *)D_002233A4)->f38;
    I_006B6158 *p;
    I_006B6158 *p2;
    B_006B6158 b;
    u8 found;
    u8 found2;
    s32 i;
    s32 id;

    if (this->f2E8 != 0) {
        if (l->f0 >= 0 && l->b.f8 == 0 && l->a.f8 == 0) {
            func_L00_0076A658(l);
            func_L00_007698F0(l);
            this->f2E8 = 0;
        }
    }
    if (l->b.f10 != this->f2EC || l->a.f10 != this->f2F0) {
        b.v = 0;
        p = 0;
        if (l->a.f0 != 0 && l->a.f4 >= 0) {
            p = &l->a.items[l->a.f4];
        }
        if (p != 0) {
            if (l->a.f8 == 0) {
                b.v = 1;
            }
        }
        if (!b.v) {
            return;
        }
        b.v = 0;
        p = 0;
        if (l->b.f0 != 0 && l->b.f4 >= 0) {
            p = &l->b.items[l->b.f4];
        }
        if (p != 0) {
            if (l->b.f8 == 0) {
                b.v = 1;
            }
        }
        if (b.v) {
            found = 0;
            this->f2EC = l->b.f10;
            id = this->f2A8;
            this->f2F0 = l->a.f10;
            p = 0;
            if (l->b.f0 != 0 && l->b.f4 >= 0) {
                p = &l->b.items[l->b.f4];
            }
            if (p != 0) {
                for (i = 0; i < p->count; i++) {
                    if (p->arr[i]->f1C == id) {
                        found = 1;
                        break;
                    }
                }
            }
            this->f2EB = found;
            found2 = 0;
            id = this->f2A8;
            p2 = 0;
            if (l->a.f0 != 0 && l->a.f4 >= 0) {
                p2 = &l->a.items[l->a.f4];
            }
            if (p2 != 0) {
                for (i = 0; i < p2->count; i++) {
                    if (p2->arr[i]->f1C == id) {
                        found2 = 1;
                        break;
                    }
                }
            }
            this->f2EA = found2;
            this->f2D8 = 0;
        }
    }
}
