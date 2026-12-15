/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004E09A0 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern void *func_L39_004BEED8(s32);

extern void func_L39_004BEF28(void *);

typedef struct S_004DF6D0 {
    s32 num;
    u8 data[16];
    u32 cksm[16];
    u32 state[16];
} S_004DF6D0;

extern void *func_0011D380(void *, const void *, unsigned int);

extern void func_L39_004DF820(void *, u8 *);

extern void *memcpy(void *, const void *, unsigned int);

extern void func_L39_004DF820(void *, u8 *);

typedef struct S_004DFB38 {
    u32 A;
    u32 B;
    u32 C;
    u32 D;
    u32 Nl;
    u32 Nh;
    u32 data[16];
    s32 num;
} S_004DFB38;

typedef struct { u8 b[64]; } __attribute__((packed)) S_004DFB88_blk;

extern void *func_0011D380(void *, const void *, unsigned int);

/* OpenSSL OBJ_NAME_init (o_names.c) */
extern void *D_L39_0046BDAC __attribute__((section(".data")));

extern void *func_L39_004BCA88(void *, void *);

extern void *D_L39_0046BDB4 __attribute__((section(".data")));

extern s32 func_1205B0(const char *, const char *);

extern void *D_L39_0046BDB8 __attribute__((section(".data")));

extern unsigned long func_L39_004BD280(const char *);

/* OpenSSL OBJ_NAME_get */

extern void *D_L39_0046BDAC __attribute__((section(".data")));

/* OpenSSL OBJ_NAME_add */

extern void *D_L39_0046BDBC __attribute__((section(".data")));

extern void *func_L39_004BEED8(s32);

extern void func_L39_004BEF28(void *);

extern void *D_L39_0046BDAC __attribute__((section(".data")));

extern void *D_L39_0046BDBC __attribute__((section(".data")));

extern void func_L39_004BEF28(void *);

typedef struct S_004E0668 {
    s32 type;
    s32 f4;
    const char *name;
} S_004E0668;

extern s32 D_L39_00453B3C __attribute__((section(".data")));

/* OpenSSL OBJ_NAME_cleanup */

extern s32 D_L39_00453B3C __attribute__((section(".data")));

extern void *D_L39_0046BDB4 __attribute__((section(".data")));

extern void *D_L39_0046BDB8 __attribute__((section(".data")));

extern void *D_L39_0046BDBC __attribute__((section(".data")));

extern unsigned long func_L39_004BD280(const char *);

extern s32 func_1205B0(const char *, const char *);

/* OpenSSL init_added (obj_dat.c) */
extern void *D_L39_0046D288 __attribute__((section(".data")));

extern void *func_L39_004BCA88(void *, void *);

typedef struct S2_004E0988 { u8 pad[8]; s32 count; } S2_004E0988;

typedef struct S_004E0988 { s32 f0; S2_004E0988 *p; } S_004E0988;

typedef struct S2_004E09A0 { u8 pad[8]; s32 count; } S2_004E09A0;
typedef struct S_004E09A0 { s32 f0; S2_004E09A0 *p; } S_004E09A0;
extern void func_L39_004F9A88(void *);
extern void func_L39_004BEF28(void *);

void func_L00_0051C7A0(void *arg) {
    S_004E09A0 *a = arg;
    if (--a->p->count == 0) {
        func_L39_004F9A88(a->p);
    }
    func_L39_004BEF28(a);
}
