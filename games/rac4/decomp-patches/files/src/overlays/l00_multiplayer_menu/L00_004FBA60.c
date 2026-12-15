/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004BFC60 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

extern u32 func_L39_004C2468(void);

extern u32 func_L39_004C2468(void);

/* OpenSSL's ssl23_get_cipher_by_char: func_L39_004C2468 is ssl3_num_ciphers, func_L39_004C2C10
   ssl3_get_cipher_by_char, func_L39_004C1DC8 ssl2_get_cipher_by_char */
typedef struct C_004BFBC0 {
    s32 valid;
    const char *name;
    unsigned long id;
    u8 pad10[0x30 - 0x10];
} C_004BFBC0;

extern u32 func_L39_004C2468(void);

extern C_004BFBC0 *func_L39_004C2C10(const u8 *);

extern C_004BFBC0 *func_L39_004C1DC8(const u8 *);

/* OpenSSL's ssl23_read/ssl23_write with a handshake_func check: func_L39_004C4EE0 is SSL_state,
   func_L39_004C4BF8 ssl_undefined_function */
typedef struct S_004BFC60 {
    u8 pad0[0x1C];
    s32 in_handshake;
    s32 (*handshake_func)(struct S_004BFC60 *);
} S_004BFC60;
extern s32 *func_0011A6E0(void);
extern s32 func_L39_004C4EE0(void *);
extern s32 func_L39_004C4BF8(void *);
extern s32 func_L39_004C3D20(void *, u8 *, s32);

s32 func_L00_004FBA60(S_004BFC60 *s, u8 *buf, s32 len) {
    s32 n;

    *func_0011A6E0() = 0;
    if ((func_L39_004C4EE0(s) & 0x3000) && !s->in_handshake) {
        if (s->handshake_func == 0) {
            func_L39_004BC6C8(0x14, 0x78, 0x44D, 0, 0);
            return -1;
        }
        n = s->handshake_func(s);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            func_L39_004BC6C8(0x14, 0x78, 0xE5, 0, 0);
            return -1;
        }
        return func_L39_004C3D20(s, buf, len);
    } else {
        func_L39_004C4BF8(s);
        return -1;
    }
}
