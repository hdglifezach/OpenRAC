/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004DDF00 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


 
typedef struct {
    u64 ks[0x180 / 8];
} KS_004DDC00;

typedef struct {
    KS_004DDC00 ks1;
    KS_004DDC00 ks2;
    KS_004DDC00 ks3;
} EDE_004DDC00;

typedef struct {
    void *cipher;
    s32 encrypt;
    s32 buf_len;
    u8 oiv[32];
    u8 iv[32];
    u8 buf[32];
    s32 num;
    void *app_data;
    s32 key_len;
    EDE_004DDC00 *cipher_data;
} CTX_004DDC00;

extern void *func_0011A370(void *, const void *, unsigned int);

void func_L00_00519D00(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    if (in != out) {
        func_0011A370(out, in, inl);
    }
}
