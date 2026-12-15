/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004CA180 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


typedef struct S54_004C91C0 {
    u8 pad0[0xE4];
    s32 fE4;
} S54_004C91C0;

typedef struct S_004C91C0 S_004C91C0;

typedef void (*Cb_004C91C0)(S_004C91C0 *, s32, s32);

typedef struct SDC_004C91C0 {
    u8 pad0[0x88];
    Cb_004C91C0 f88;
    s32 f8C;
} SDC_004C91C0;

struct S_004C91C0 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    s32 (*f20)(S_004C91C0 *);
    u8 pad24[0x54 - 0x24];
    S54_004C91C0 *f54;
    u8 pad58[0xCC - 0x58];
    Cb_004C91C0 fCC;
    s32 fD0;
    u8 padD4[0xDC - 0xD4];
    SDC_004C91C0 *fDC;
    u8 padE0[0x110 - 0xE0];
    u32 f110;
};

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

struct S_004C9368;

struct S3_004C9368;

typedef struct E_004C9368 {
    s32 (*enc)(struct S_004C9368 *, s32);
    s32 (*mac)(struct S_004C9368 *, u8 *, s32);
} E_004C9368;

typedef struct M_004C9368 {
    char _p0[0x54];
    E_004C9368 *enc;
} M_004C9368;

typedef struct S_004C9368 {
    s32 version;
    s32 f4;
    M_004C9368 *method;
    char _pC[0x54 - 0xC];
    struct S3_004C9368 *s3;
    char _p58[0x74 - 0x58];
    s32 mac_size;
    void *write_hash;
    void *enc_write_ctx;
    char _p80[0xB0 - 0x80];
    void *session;
} S_004C9368;

typedef struct B_004C9368 {
    char _p0[8];
    s32 left;
    s32 offset;
    u8 *buf;
} B_004C9368;

typedef struct R_004C9368 {
    s32 type;
    u32 length;
    s32 f8;
    u8 *data;
    u8 *input;
} R_004C9368;

typedef struct S3_004C9368 {
    char _p0[0x9C];
    B_004C9368 wbuf;
    char _pB0[0xCC - 0xB0];
    R_004C9368 wrec;
    char _pE0[0xE8 - 0xE0];
    u32 wpend_tot;
    s32 wpend_type;
    s32 wpend_ret;
    u8 *wpend_buf;
    char _pF8[0x10C - 0xF8];
    s32 alert_dispatch;
} S3_004C9368;

struct S_004C9568;

extern s32 func_L39_004CA000(void *);

extern void *func_0011D380(void *, const void *, unsigned int);

typedef struct S2_004C9568 {
    u8 pad0[0xA4];
    s32 xA4;
    s32 xA8;
    s32 xAC;
    u8 padB0[0x38];
    s32 xE8;
    s32 xEC;
    s32 xF0;
    s32 xF4;
} S2_004C9568;

typedef struct S_004C9568 {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[4];
    s32 x18;
    u8 pad1C[0x38];
    S2_004C9568 *p54;
} S_004C9568;

extern void func_L39_004BC6C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

typedef struct REC_004C9678 {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
} REC_004C9678;

typedef struct S3_004C9678 {
    u64 flags;
    u8 pad8[0x94 - 8];
    s32 f94;
    u8 pad98[0xB4 - 0x98];
    REC_004C9678 rrec;
    u8 padC4[0x100 - 0xC4];
    s32 f100;
    s32 f104;
    s32 f108;
    u8 pad10C[0x114 - 0x10C];
    s32 f114;
    s32 f118;
    u8 pad11C[0x120 - 0x11C];
    s32 f120;
} S3_004C9678;

typedef struct SESS_004C9678 {
    u8 pad0[0xAC];
    s32 fAC;
} SESS_004C9678;

typedef struct S_004C9678 S_004C9678;

typedef void (*Cb3_004C9678)(S_004C9678 *, s32, s32);

typedef void (*Cb4_004C9678)(S_004C9678 *, s32, s32, s32);

typedef struct CTX_004C9678 {
    u8 pad0[0x7C];
    Cb3_004C9678 f7C;
    Cb4_004C9678 f80;
    s32 f84;
    Cb3_004C9678 f88;
    s32 f8C;
} CTX_004C9678;

struct S_004C9678 {
    s32 f0;
    u8 pad4[0x18 - 4];
    s32 f18;
    s32 f1C;
    s32 (*f20)(S_004C9678 *);
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[0x54 - 0x3C];
    S3_004C9678 *f54;
    u8 pad58[0x70 - 0x58];
    s32 f70;
    u8 pad74[0xB0 - 0x74];
    SESS_004C9678 *fB0;
    u8 padB4[0xC0 - 0xB4];
    Cb3_004C9678 fC0;
    Cb4_004C9678 fC4;
    s32 fC8;
    Cb3_004C9678 fCC;
    s32 fD0;
    u8 padD4[0xDC - 0xD4];
    CTX_004C9678 *fDC;
};

extern void func_L39_004CBA18(void *, void *);

extern void *func_0011D380(void *, const void *, unsigned int);

typedef struct ENC_004C9E08 {
    u8 pad0[8];
    s32 (*setup_key_block)(void *);
    u8 padC[4];
    s32 (*change_cipher_state)(void *, s32);
    s32 (*final_finish_mac)(void *, s32, s32, u8 *, s32, u8 *);
    u8 pad18[8];
    u8 client_label[0x14];
    s32 client_len;
    u8 server_label[0x14];
    s32 server_len;
} ENC_004C9E08;

typedef struct METH_004C9E08 {
    u8 pad0[0x54];
    ENC_004C9E08 *enc;
} METH_004C9E08;

typedef struct S3_004C9E08 {
    unsigned long flags;
    u8 pad8[0xF0];
    s32 fF8;
    s32 fFC;
    u8 pad100[0x28];
    u8 finish_md[4];
    u8 pad12C[0x30];
    s32 new_cipher;
    u8 pad160[0x28];
    s32 key_block;
} S3_004C9E08;

typedef struct SESS_004C9E08 {
    u8 pad0[0xAC];
    s32 cipher;
} SESS_004C9E08;

typedef struct CTX_004C9E08 {
    u8 pad0[0x7C];
    void (*info_callback)(void *, s32, s32);
} CTX_004C9E08;

typedef struct S_004C9E08 {
    u8 pad0[8];
    METH_004C9E08 *method;
    u8 padC[0x24];
    s32 state;
    u8 pad34[0x20];
    S3_004C9E08 *s3;
    u8 pad58[0x58];
    SESS_004C9E08 *session;
    u8 padB4[0xC];
    void (*info_callback)(void *, s32, s32);
    u8 padC4[0x18];
    CTX_004C9E08 *ctx;
} S_004C9E08;

extern void func_L39_004CBA18(void *, void *);

extern s32 func_L39_004CA000(void *);

typedef struct SV_004C9F50 {
    u8 pad0[0x50];
    s32 (*f50)(s32);
} SV_004C9F50;

typedef struct SW_004C9F50 {
    u8 pad0[0x54];
    SV_004C9F50 *f54;
} SW_004C9F50;

typedef struct SX_004C9F50 {
    u8 pad0[0xA4];
    s32 fA4;
    u8 padA8[0x10C - 0xA8];
    s32 f10C;
    u8 f110;
    u8 f111;
} SX_004C9F50;

typedef struct S_004C9F50 {
    u8 pad0[8];
    SW_004C9F50 *f8;
    u8 padC[0x54 - 0xC];
    SX_004C9F50 *f54;
    u8 pad58[0xB0 - 0x58];
    void *fB0;
    u8 padB4[0xDC - 0xB4];
    void *fDC;
} S_004C9F50;

typedef void (*Fn_004CA000)();

typedef struct P_004CA000 {
    char p0[0x10C];
    s32 f10C;
    s8 f110;
    s8 f111;
} P_004CA000;

typedef struct V_004CA000 {
    char p0[0x7C];
    Fn_004CA000 f7C;
    Fn_004CA000 f80;
    s32 f84;
} V_004CA000;

typedef struct S_004CA000 {
    char p0[0x10];
    s32 f10;
    char p14[4];
    s32 f18;
    char p1C[0x38];
    P_004CA000 *f54;
    char p58[0x68];
    Fn_004CA000 fC0;
    Fn_004CA000 fC4;
    s32 fC8;
    char pCC[0x10];
    V_004CA000 *fDC;
    s32 fE0;
} S_004CA000;

typedef struct S3C_004CA180 {
    s32 f0;
    s32 f4;
} S3C_004CA180;

typedef struct S_004CA180 {
    u8 pad0[0x3C];
    S3C_004CA180 *f3C;
    s32 f40;
    s32 f44;
} S_004CA180;

s32 func_L00_00505F80(void *arg0, s32 type) {
    S_004CA180 *s = arg0;
    s32 n;

    n = func_L00_00504FC0(arg0, type, s->f3C->f4 + s->f44, s->f40);
    if (n == s->f40) {
        return 1;
    }
    if (n < 0) {
        return -1;
    }
    s->f40 -= n;
    s->f44 += n;
    return 0;
}
