/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C30E0 (L39) via speedup/port_full.py; names from relocations vs retail. */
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

extern void func_L39_004DD250(s32);

extern void func_L39_004CC510(void *, void (*)(void *));

extern void func_L39_004CC510(void *, void (*)(void *));

extern void func_L39_004DD250(s32);

extern s32 D_L39_004650FC __attribute__((section(".data")));

extern s32 func_L39_004C9678(void *, s32, void *, s32);

extern s32 *func_0011A6E0(void);

extern s32 func_L39_004C31D8(void *);

extern s32 *func_0011A6E0(void);

extern s32 func_L39_004C31D8(void *);

extern s32 func_L39_004C9678(void *, s32, void *, s32);

typedef struct {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
} R_004C30E0;
typedef struct {
    u8 pad0[0xB4];
    R_004C30E0 rrec;
} S3_004C30E0;
typedef struct {
    u8 pad0[0x54];
    S3_004C30E0 *s3;
} S_004C30E0;

extern void *func_0011D380(void *, const void *, unsigned int);

s32 func_L00_004FEEE0(S_004C30E0 *s, u8 *buf, u32 len) {
    R_004C30E0 *rr = &s->s3->rrec;
    u32 n;

    if (rr->length == 0 || rr->type != 0x17) {
        n = func_L39_004C3000((void *)s, buf, 1);
        if ((s32)n <= 0) {
            return n;
        }
        rr->length++;
        rr->off--;
    }
    n = len;
    if (rr->length < n) {
        n = rr->length;
    }
    func_0011D380(buf, rr->data + rr->off, n);
    return n;
}
