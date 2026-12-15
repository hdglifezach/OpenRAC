/* cflags: @ee29 -O2 -G0 */
/* from E:/OpenRAC-Deadlocked/OpenRAC/games/rac3/decomp/src\boot_elf\core\131178.c */
#include "common.h"


/* libmpeg: decode loop over the pictures of a buffer (IPU/DMA polling); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;           /* 0x12C */
    u8 pad130[0x6DC - 0x130];
    s32 x6DC;           /* 0x6DC: first of an array of 0x140-byte entries */
    u8 pad6E0[0x820 - 0x6E0];
    s32 x820;           /* 0x820 */
    u8 pad824[0x848 - 0x824];
    s32 x848;           /* 0x848 */
    s32 x84C;           /* 0x84C */
    u8 pad850[0x868 - 0x850];
    s32 x868;           /* 0x868 */
    u8 pad86C[0x878 - 0x86C];
    s32 x878;           /* 0x878 */
} S_1315D8;

extern s32 func_00140198();
extern void func_0013EFD8();
extern void func_00142308();
extern void func_001464D0();
extern void func_00146570();
extern s32 func_0013EEB0();
extern s32 func_0013E968();
extern s32 func_0013E410();
extern s32 func_0013F018();
extern s32 func_0013CFE0();
extern void func_0013D6B8();
extern s32 func_00146638();
extern char D_00195268[];

s32 func_0013DB18(S_1315D8 *p, s32 n) {
    s32 buf[8];
    s32 buf20[4];
    s32 buf30[4];
    s32 i, k;
    s32 a48, a4C, a50;
    s32 r;

    i = 0;
    k = 0;
    r = func_00140198(p, n, &i, &k, buf);
    if (r != 0) {
        return r;
    }
    p->x12C = 0;
    for (;;) {
        s32 ok;
        if (!(i < n)) {
            return 0;
        }
        *(s32 *)((u8 *)p + p->x820 * 0x140 + 0x6DC) = 0;
        ok = 1;
        func_0013EFD8(p);
        while (*(volatile s32 *)0x1000B020 != 0 && !(*(volatile s32 *)0x10002010 & 0x4000)) {
            if (*(volatile s32 *)0x1000B420 == 0 && !(*(volatile s32 *)0x1000B400 & 0x100)) {
                func_00142308(p->x868);
            }
            if (p->x878 != 0) {
                func_001464D0();
                r = 0;
                goto done;
            }
        }
        {
            s32 bp = *(volatile s32 *)0x10002020;
            long top = *(volatile long *)0x10002030;
            s32 v;
            p->x848 = top;
            if (top < 0) {
                s32 b = bp & 0x1F;
                if (b != 0) {
                    v = 0x20 - b;
                } else {
                    v = 0;
                }
            } else {
                v = 0x20;
            }
            p->x84C = v;
        }
        if (*(volatile s32 *)0x10002010 & 0x4000) {
            func_00146570(p);
            ok = 0;
        }
        r = ok;
    done:
        if (r == 0) {
            return p->x878 == 0 ? 2 : 4;
        }
        if (k == 0) {
            if (func_0013EEB0(p, 0x17) == 0 || p->x12C != 0) {
                p->x12C = 0;
                return 3;
            }
            k = func_0013E968(p);
            if (p->x12C != 0) {
                p->x12C = 0;
                return 1;
            }
        }
        if (!(i < n)) {
            func_00146638(p, D_00195268);
            return 2;
        }
        if (k == 1) {
            if (func_0013E410(p, &a48, &a4C, &a50, buf, buf20, buf30) == 0) {
                p->x12C = 0;
                return 1;
            }
        } else {
            if (func_0013F018(p, buf, &a4C, buf20, &a48) == 0) {
                p->x12C = 0;
                return 2;
            }
        }
        if (func_0013CFE0(p, i, k, a48, a4C, buf, buf20, buf30) == 0) {
            p->x12C = 0;
            return 2;
        }
        if (i != 0) {
            func_0013D6B8(p, p->x820 ^ 1);
        }
        i++;
        p->x820 ^= 1;
        k--;
    }
}

