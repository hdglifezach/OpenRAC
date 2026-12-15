/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C2C10 (L39) via speedup/port_full.py; names from relocations vs retail. */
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

/* ssl3_get_cipher_by_char (OpenSSL 0.9.x s3_lib.c) */
typedef struct {
    s32 valid;
    char *name;
    u64 id;
    u8 pad10[0x28 - 0x10];
} SSL_CIPHER_004C2C10;

extern s32 D_L39_004650FC __attribute__((section(".data")));
extern SSL_CIPHER_004C2C10 *D_L39_00443710[];
extern SSL_CIPHER_004C2C10 D_L39_00464AD0[];
extern s32 D_L39_004C4130[];
extern void func_0011E788(void *, s32, s32, void *);
extern void *func_L39_004E0D60(void *, void *, s32, s32, void *);

SSL_CIPHER_004C2C10 *func_L00_004FEA10(const u8 *p) {
    SSL_CIPHER_004C2C10 c, *cp = &c, **cpp;
    u64 id;
    s32 i;

    if (D_L39_004650FC) {
        D_L39_004650FC = 0;
        for (i = 0; i < 0x23; i++) {
            D_L39_00443710[i] = &D_L39_00464AD0[i];
        }
        func_0011E788(D_L39_00443710, 0x23, 4, D_L39_004C4130);
    }
    id = 0x03000000L | ((u64)p[0] << 8) | (u64)p[1];
    c.id = id;
    cpp = func_L39_004E0D60(&cp, D_L39_00443710, 0x23, 4, D_L39_004C4130);
    if (cpp == 0 || !(*cpp)->valid) {
        return 0;
    }
    return *cpp;
}
