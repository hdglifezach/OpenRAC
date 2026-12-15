/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C2EA8 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern void func_L39_004BEF28(void *);

extern void func_L39_004C2778(void *);

typedef struct S3_004C2648 {
    u8 pad0[0x94];
    u8 *rbuf_buf;
    s32 rbuf_len;
    u8 pad9C[0x10];
    u8 *wbuf_buf;
    s32 wbuf_len;
    u8 padB4[4];
    s32 fB8;
    s32 fBC;
    u8 padC0[8];
    void *fC8;
    u8 padCC[0x2C];
    void *fF8;
    void *fFC;
    u8 pad100[0x14];
    s32 f114;
    s32 f118;
    s32 f11C;
    s32 f120;
    u8 pad124[0x198 - 0x124];
} S3_004C2648;

typedef struct S_004C2648 {
    s32 version;
    u8 pad4[0x48];
    s32 f4C;
    u8 pad50[4];
    S3_004C2648 *s3;
} S_004C2648;

extern void func_L39_004BEF28(void *);

extern void func_L39_004C2778(void *);

extern void func_L39_004C4E68(void *);

extern void func_L39_004DD250(s32);

extern void func_L39_004CC510(void *, void (*)(void *));

extern void func_L39_004CC510(void *, void (*)(void *));

extern void func_L39_004DD250(s32);

extern s32 D_L39_004650FC __attribute__((section(".data")));

typedef struct {
    s64 flags;
    s32 delay_buf_pop_ret;
    u8 padC[0x114 - 0xC];
    s32 renegotiate;
} S3_004C2EA8;
typedef struct {
    u8 pad0[0x10];
    void *wbio;
    void *bbio;
    s32 rwstate;
    u8 pad1C[0x54 - 0x1C];
    S3_004C2EA8 *s3;
} S_004C2EA8;

extern s32 *func_0011A6E0(void);
extern s32 func_L39_004C31D8(void *);
extern s32 func_L39_004C91C0(void *, s32, const void *, s32);
extern s64 func_L39_004DAE48(void *, s32, s32, void *);

s32 func_L00_004FECA8(S_004C2EA8 *s, const void *buf, s32 len) {
    s32 ret, n;

    *func_0011A6E0() = 0;
    if (s->s3->renegotiate) {
        func_L39_004C31D8(s);
    }
    if ((s->s3->flags & 4) && s->wbio == s->bbio) {
        if (s->s3->delay_buf_pop_ret == 0) {
            ret = func_L39_004C91C0(s, 0x17, buf, len);
            if (ret <= 0) {
                return ret;
            }
            s->s3->delay_buf_pop_ret = ret;
        }
    flush:
        s->rwstate = 2;
        n = func_L39_004DAE48(s->wbio, 0xB, 0, 0);
        if (n <= 0) {
            return n;
        }
        s->rwstate = 1;
        func_L39_004C4E68(s);
        s->s3->flags &= ~4;
        ret = s->s3->delay_buf_pop_ret;
        s->s3->delay_buf_pop_ret = 0;
    } else {
        ret = func_L39_004C91C0(s, 0x17, buf, len);
        if (ret <= 0) {
            return ret;
        }
        if ((s->s3->flags & 4) && s->wbio == s->bbio) {
            s->s3->delay_buf_pop_ret = ret;
            goto flush;
        }
    }
    return ret;
}
