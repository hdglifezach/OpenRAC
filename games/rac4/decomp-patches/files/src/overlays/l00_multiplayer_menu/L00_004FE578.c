/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C2778 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern void func_L39_004BEF28(void *);

extern void func_L00_004FE578(void *);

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

extern void func_L00_004FE578(void *);

typedef struct {
    u8 pad0[0x160];
    void *f160;
    u8 pad164[0x17C - 0x164];
    void *f17C;
} S3_004C2778;
typedef struct {
    u8 pad0[0x54];
    S3_004C2778 *s3;
} S_004C2778;

extern void func_L39_004EBF88(void *);
extern void func_L39_004DD250(s32);
extern void func_L39_004BBE28(void *);
extern void func_L39_004CC510(void *, void (*)(void *));

void func_L00_004FE578(void *arg0) {
    S_004C2778 *s = arg0;

    func_L39_004EBF88(s);
    if (s->s3->f160 != 0) {
        func_L39_004DD250((s32)s->s3->f160);
        s->s3->f160 = 0;
    }
    if (s->s3->f17C != 0) {
        func_L39_004CC510(s->s3->f17C, func_L39_004BBE28);
        s->s3->f17C = 0;
    }
}
