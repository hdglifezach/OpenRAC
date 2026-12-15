/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C3000 (L39) via speedup/port_full.py; names from relocations vs retail. */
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

typedef struct {
    u8 pad0[0x114];
    s32 renegotiate;
    u8 pad118[8];
    s32 in_read_app_data;
} S3_004C3000;
typedef struct {
    u8 pad0[0x1C];
    s32 in_handshake;
    u8 pad20[0x54 - 0x20];
    S3_004C3000 *s3;
} S_004C3000;

extern s32 *func_0011A6E0(void);
extern s32 func_L39_004C31D8(void *);
extern s32 func_L39_004C9678(void *, s32, void *, s32);
extern long func_L39_004DE0F0(void);

s32 func_L00_004FEE00(S_004C3000 *s, void *buf, s32 len) {
    s32 ret;

    *func_0011A6E0() = 0;
    if (s->s3->renegotiate) {
        func_L39_004C31D8(s);
    }
    s->s3->in_read_app_data = 1;
    ret = func_L39_004C9678(s, 0x17, buf, len);
    if (ret == -1 && s->s3->in_read_app_data == 0) {
        func_L39_004DE0F0();
        s->s3->in_read_app_data = 0;
        s->in_handshake++;
        ret = func_L39_004C9678(s, 0x17, buf, len);
        s->in_handshake--;
    } else {
        s->s3->in_read_app_data = 0;
    }
    return ret;
}
