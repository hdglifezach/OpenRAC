/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C00E8 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


typedef struct B_004BFE20 {
    s32 pad0;
    u8 *buf;
} B_004BFE20;

typedef struct S_004BFE20 {
    u8 pad0[0x10];
    s32 wbio;
    u8 pad14[0x18 - 0x14];
    s32 rwstate;
    u8 pad1C[0x3C - 0x1C];
    B_004BFE20 *init_buf;
    s32 init_num;
    s32 init_off;
} S_004BFE20;

struct SSL_004C00E8;

extern s32 D_L39_0046491C __attribute__((section(".data")));

extern s32 func_L00_004FBEE8(struct SSL_004C00E8 *);

/* OpenSSL ssl2_connect (s2_clnt.c) */
typedef void (*CB_004C00E8)(void *, s32, s32);

typedef struct B_004C04D0 BUF_004C00E8; /* BUF_MEM, laid out by func_L39_004C04D0 */

typedef struct {
    u8 pad0[0x4];
    s32 clear_text;
} S2_004C00E8;

typedef struct {
    u8 pad0[0x4C];
    s32 sess_connect;
    u8 pad50[0x54 - 0x50];
    s32 sess_connect_good;
    u8 pad58[0x70 - 0x58];
    s32 sess_hit;
    u8 pad74[0x7C - 0x74];
    CB_004C00E8 info_callback;
} CTX_004C00E8;

typedef struct SSL_004C00E8 {
    s32 version;
    s32 type;
    u8 pad8[0x1C - 0x8];
    s32 in_handshake;
    void (*handshake_func)(void);
    s32 server;
    u8 pad28[0x2C - 0x28];
    s32 shutdown;
    s32 state;
    u8 pad34[0x3C - 0x34];
    BUF_004C00E8 *init_buf;
    s32 init_num;
    u8 pad44[0x50 - 0x44];
    S2_004C00E8 *s2;
    u8 pad54[0x5C - 0x54];
    s32 hit;
    u8 pad60[0xC0 - 0x60];
    CB_004C00E8 info_callback;
    u8 padC4[0xDC - 0xC4];
    CTX_004C00E8 *ctx;
} SSL_004C00E8;

struct S_004C04D0;
struct SSL_004C09B0;
struct S_004C0BD8;
extern void *func_L39_004E5090(void);
extern s32 func_L39_004E5058(void *, s32);
extern void func_L39_004DE0C8(void);
extern s32 *func_0011A6E0(void);
extern BUF_004C00E8 *func_L39_004DB110(void);
extern void func_L39_004DB168(BUF_004C00E8 *);
extern s32 func_L39_004DB1C0(BUF_004C00E8 *, s32);
extern void func_L39_004C3CC0(void);
extern s32 func_L39_004C2068(void *);
extern s32 func_L39_004C09B0(struct SSL_004C09B0 *);
extern s32 func_L39_004C04D0(struct S_004C04D0 *);
extern s32 func_L39_004C0BD8(struct S_004C0BD8 *);
extern s32 func_L39_004C19B8(void *, s32);
extern s32 func_L39_004C0E50(void *);
extern s32 func_L39_004C1318(void *);
extern s32 func_L39_004C1478(void *);
extern s32 func_L39_004C0EC8(void *);
extern void func_L39_004C47F8(void *, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

s32 func_L00_004FBEE8(SSL_004C00E8 *s) {
    BUF_004C00E8 *buf;
    s32 ret = -1;
    CB_004C00E8 cb = 0;
    s32 new_state, state;

    func_L39_004E5058(func_L39_004E5090(), 2);
    func_L39_004DE0C8();
    *func_0011A6E0() = 0;

    if (s->info_callback != 0) {
        cb = s->info_callback;
    } else {
        cb = s->ctx->info_callback;
    }

    s->in_handshake++;

    for (;;) {
        state = s->state;

        switch (s->state) {
        case 0x1000:
        case 0x1003:
        case 0x4000:
        case 0x5000:
            s->server = 0;
            if (cb != 0) {
                cb(s, 0x10, 1);
            }
            s->version = 2;
            s->type = 0x1000;
            buf = s->init_buf;
            if (buf == 0 && (buf = func_L39_004DB110()) == 0) {
                ret = -1;
                goto end;
            }
            if (!func_L39_004DB1C0(buf, 0x800)) {
                ret = -1;
                goto end;
            }
            s->init_buf = buf;
            s->state = 0x1010;
            s->init_num = 0;
            s->ctx->sess_connect++;
            s->handshake_func = func_L39_004C3CC0;
            if (!func_L39_004C2068(s)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x1010:
        case 0x1011:
            s->shutdown = 0;
            ret = func_L39_004C09B0((struct SSL_004C09B0 *)s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1020;
            break;

        case 0x1020:
        case 0x1021:
            ret = func_L39_004C04D0((struct S_004C04D0 *)s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            if (!s->hit) {
                s->state = 0x1030;
                break;
            } else {
                s->state = 0x1080;
                break;
            }

        case 0x1030:
        case 0x1031:
            ret = func_L39_004C0BD8((struct S_004C0BD8 *)s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1080;
            break;

        case 0x1080:
            if (!func_L39_004C19B8(s, 1)) {
                ret = -1;
                goto end;
            }
            s->s2->clear_text = 0;
            s->state = 0x1040;
            break;

        case 0x1040:
        case 0x1041:
            ret = func_L39_004C0E50(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1060;
            break;

        case 0x1060:
        case 0x1061:
            ret = func_L39_004C1318(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1070;
            break;

        case 0x1070:
        case 0x1071:
            ret = func_L39_004C1478(s);
            if (ret <= 0) {
                goto end;
            }
            break;

        case 0x1050:
        case 0x1051:
        case 0x1052:
        case 0x1053:
        case 0x1090:
            ret = func_L39_004C0EC8(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1070;
            break;

        case 3:
            if (s->init_buf != 0) {
                func_L39_004DB168(s->init_buf);
                s->init_buf = 0;
            }
            s->init_num = 0;
            func_L39_004C47F8(s, 1);
            if (s->hit) {
                s->ctx->sess_hit++;
            }
            ret = 1;
            s->ctx->sess_connect_good++;
            if (cb != 0) {
                cb(s, 0x20, 1);
            }
            goto end;

        default:
            func_L39_004BC6C8(0x14, 0x7B, 0xFF, 0, 0);
            return -1;
        }

        if (cb != 0 && s->state != state) {
            new_state = s->state;
            s->state = state;
            cb(s, 0x1001, 1);
            s->state = new_state;
        }
    }
end:
    s->in_handshake--;
    if (cb != 0) {
        cb(s, 0x1002, ret);
    }
    return ret;
}
