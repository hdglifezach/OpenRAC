/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004CBB38 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


typedef struct S2_004CB730 {
    u8 pad0[0x1C];
    void *f1C;
    u8 pad20[0x38 - 0x20];
    unsigned long f38;
} S2_004CB730;

typedef struct S1_004CB730 {
    s32 f0;
    u8 pad4[0x44 - 0x4];
    s32 f44;
    u8 f48[0x68 - 0x48];
    s32 f68;
    u8 f6C[0xA0 - 0x6C];
    unsigned long fA0;
} S1_004CB730;

typedef struct S0_004CB730 {
    s32 f0;
    u8 pad4[0x8C - 0x4];
    s32 f8C;
    u8 f90[0xB0 - 0x90];
    S1_004CB730 *fB0;
    u8 padB4[0xDC - 0xB4];
    S2_004CB730 *fDC;
} S0_004CB730;

extern void func_L00_00507938();

extern s32 func_L39_004BECC0(s32, s32, char *, s32);

extern char D_L39_00475EE8[];

struct S_004CBE68;

extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);

extern s32 func_L39_004CBAA8(void *, void *);

typedef struct S_004CBA18 {
    char pad0[0x44];
    s32 f44;
} S_004CBA18;

extern char D_L39_00475EE8[];

extern s32 func_L39_004BECC0(s32, s32, char *, s32);

extern s32 func_L39_004CBAA8(void *, void *);

typedef struct S_004CBAA8_Item { u8 pad[0x8C]; s32 f8C; } S_004CBAA8_Item;

typedef struct S_004CBAA8_Obj {
    u8 pad[0x1C];
    s32 f1C;
    u8 pad20[0x24];
    void (*f44)(struct S_004CBAA8_Obj *, S_004CBAA8_Item *);
} S_004CBAA8_Obj;

struct S_004CBE68;

extern void func_L00_00507938();

/* OpenSSL SSL_SESSION_free (ssl_sess.c) */
typedef struct {
    char _p0[0x8];
    char key_arg[0x8];
    char _p10[0x14 - 0x10];
    char master_key[0x30];
    char _p44[0x48 - 0x44];
    char session_id[0x20];
    char _p68[0x90 - 0x68];
    void *sess_cert;
    void *peer;
    s32 references;
    char _p9C[0xA8 - 0x9C];
    s32 fA8;
    char _pAC[0xB8 - 0xAC];
    void *ciphers;
    char ex_data[0xD0 - 0xBC];
} S_004CBB38;

extern s32 D_L39_00465704 __attribute__((section(".data")));
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004DEE70(s32, void *, void *);
extern void func_0011D534(void *, s32, s32);
extern void func_L39_004E5168(s32);
extern void func_L39_004C3498(void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004CC538(void *);
extern void func_L39_004BEF28(void *);

void func_L00_00507938(void *arg0) {
    S_004CBB38 *ss = arg0;
    s32 i;

    i = func_L39_004BECF0(&ss->references, -1, 0xE, D_L39_00475EE8, 0x172);
    if (i > 0) {
        return;
    }
    func_L39_004DEE70(D_L39_00465704, ss, ss->ex_data);
    func_0011D534(ss->key_arg, 0, sizeof(ss->key_arg));
    func_0011D534(ss->master_key, 0, sizeof(ss->master_key));
    func_0011D534(ss->session_id, 0, sizeof(ss->session_id));
    if (ss->fA8 != 0) {
        func_L39_004E5168(ss->fA8);
    }
    if (ss->sess_cert != 0) {
        func_L39_004C3498(ss->sess_cert);
    }
    if (ss->peer != 0) {
        func_L39_004BBBA0(ss->peer);
    }
    if (ss->ciphers != 0) {
        func_L39_004CC538(ss->ciphers);
    }
    func_0011D534(ss, 0, sizeof(S_004CBB38));
    func_L39_004BEF28(ss);
}
