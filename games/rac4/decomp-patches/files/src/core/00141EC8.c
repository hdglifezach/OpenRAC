/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"


/* The EE's ordering and interrupt instructions as Sony's library code has them in compiled
 * functions: inline functions with inline asm (AGENTS.md, "CPU helpers"). The compiler cannot emit
 * them; retail's Sony library code has a sync between hardware register accesses (11F2A0.c,
 * 12C4B0.c, 12C9A0.c, 132D48.c). rac1-decomp's include/common.h defines the same four.
 * Functions call these, never write the asm themselves, and only where retail has the instruction.
 */
static __inline__ void CpuSync(void) { __asm__ __volatile__("sync"); }
static __inline__ void CpuSyncP(void) { __asm__ __volatile__("sync.p"); }
static __inline__ void CpuEnableInt(void) { __asm__ __volatile__("ei"); }
static __inline__ void CpuDisableInt(void) { __asm__ __volatile__("di"); }

/* $gp, as Sony's library code reads and switches it (the maintainer, 2026-11-19). SN cc1 has no C form for it:
 * $gp is a fixed register. Three forms, as retail has them:
 * - CpuGetGp(): a copy of $gp in another register, `daddu rd, $gp, $0` (func_00122810).
 * - CpuGp(): $gp itself, for a store of the register (`sw $gp, ...`: func_0012AA78, func_0012FD50); a $28
 *   register variable, here only: an asm move would add the copy retail does not have.
 * - CpuSwapGp(p): $gp set to p and its old value returned, the two moves together (func_00135818).
 * Retail's boot_elf reads $gp into a register 29 times and stores it 4 times. */
static __inline__ void *CpuGetGp(void) { void *r; __asm__ __volatile__("move %0, $28" : "=r"(r)); return r; }
static __inline__ void *CpuGp(void) { register void *gp __asm__("$28"); return gp; }
static __inline__ void *CpuSwapGp(void *p) {
    void *old;
    __asm__ __volatile__("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(p) : "memory");
    return old;
}

/* CpuStoreGp(p): $gp stored at p, `sw $gp, ...`, with the memory clobber retail shows (issue #67's
 * "store it into a field", the maintainer, 2026-11-28). iSetTimerHandler (func_00125A70) stores $gp
 * into the timer entry and then loads the entry's mode word again, although it has just stored it
 * from a register: an asm that may write memory, as the switches above, and not the plain store of
 * CpuGp() (func_0012AA78, func_0012FD50 keep their values across their store). */
static __inline__ void CpuStoreGp(void **p) { __asm__ __volatile__("sw $28, %0" : "=m"(*p) : : "memory"); }

/* CpuLoadGp(p) and CpuSetGp(p): the switch around a callback when the saved gp is in memory (issue
 * #67, the maintainer, 2026-11-28). Retail loads it straight into $gp, `daddu rd, $gp, $0; lw $gp,
 * ...`, and sets the old value back with the one move `daddu $gp, rs, $0`, where CpuSwapGp() has a
 * register for the new gp and two moves: the libcdvd power-off handler (func_0012ADC8) and two SIF
 * callbacks (func_00123118, func_0012EDD0). */
static __inline__ void *CpuLoadGp(void **p) {
    void *old;
    __asm__ __volatile__("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(*p) : "memory");
    return old;
}
static __inline__ void CpuSetGp(void *p) { __asm__ __volatile__("move $28, %0" : : "r"(p) : "memory"); }

/* COP0 Count ($9), the EE's cycle counter, as `mfc0 rd, Count` (the maintainer, 2026-11-28). The
 * compiler cannot read a COP0 register; retail reads Count in compiled code to time a piece of
 * work: func_L39_0057CEB0 (multiplayer levels 39-53) reads it on entry, keeps the value in a stack
 * slot across its calls, reads it again at the end and stores the difference, each read scheduled
 * between ordinary compiled code. `volatile`: every read is a new value, so two reads must stay two
 * and keep their place. */
static __inline__ unsigned int CpuGetCount(void) {
    unsigned int count;
    __asm__ __volatile__("mfc0 %0, $9" : "=r"(count));
    return count;
}



/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int func_00121760();
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 func_00124920(void);
extern void func_00124970_00133BB8(void);
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} S_133C58;
void func_00134D68(void *s);
void func_00134D60(void *s);
int func_00132970(void *s, int n);
int func_00132888_00133C58(void *s, int n);
void func_00134C00_00133C58(void *s, int n);
int func_00132428(void *s);
void func_0013A150(void *s, char *fmt, int x);
extern s32 func_0013A0F8();
extern char D_00151DF8[];
extern char D_00151E20[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} Fb_133DF8;
typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    s32 f118[3];
    s32 f124;
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    Fb_133DF8 fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} S_133DF8;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    S_133DF8 *q;
} H_133DF8;
extern void func_00136000();
extern u32 func_00136010();
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} S_134460;
extern u32 func_00132888();
extern void func_00134C00();
extern void func_001349F8();
typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} S_1345A8;
extern char D_00151E60[];
extern char D_00151E88[];
int func_00132888_001345A8(void *s, int n);
extern s32 func_0013A0F8();
typedef struct {
    u8 pad0[0x828];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
} S_1346E8;
extern u32 func_00132888();
extern void func_00134BC8(S_1346E8 *);
extern s32 func_0013A0F8();
extern char D_00151EA8[];
extern char D_00151ED0[];
typedef struct { u8 pad[0x878]; s32 x878; } S_1349F8;
typedef struct { void (*f[11])(S_1349F8 *); } T_1349F8;
extern void func_00134D68_001349F8(S_1349F8 *);
extern void func_00134D60_001349F8(S_1349F8 *);
extern void func_00134C00_001349F8(S_1349F8 *, s32);
extern s32 func_00132970_001349F8(S_1349F8 *, s32);
extern u32 func_00132888_001349F8(S_1349F8 *, s32);
extern u8 D_00151FB8[];
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} S_134C08;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_134C08;
extern void func_00134D68_00134C08();
extern void func_00134C00();
extern s32 func_00132970_00134C08();
extern u32 func_00132888();
extern void func_00134110();
extern void func_001343C0();
extern void func_00134460();
extern s32 func_00135D50(s32, s32 *);
extern u32 func_00132888();
typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} S_134DB8;
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} S_134EE0;
extern u32 func_00132888();
typedef struct {
    u8 pad0[0x68];
} Fb_1350A8;
typedef struct {
    Fb_1350A8 *a;
    Fb_1350A8 *b;
    s32 pad;
    Fb_1350A8 *c;
} G_1350A8;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x18 - 0x10];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*f24)();
    u8 pad28[0x30 - 0x28];
    s32 (*f30)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 f8C;
    long f90;
    s32 f98;
    s32 f9C;
    long fA0;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xC0 - 0xB4];
    s32 fC0;
    s32 fC4;
    s32 fC8[14];
    long f100;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118[4];
    u8 pad128[0x1C8 - 0x128];
    G_1350A8 g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 f85C;
    s32 f860;
    s32 f864;
    void *f868;
} D_1350A8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10 - 0xC];
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    D_1350A8 *f40;
} M_1350A8;
extern char D_00152058[];
extern char D_00152008[];
extern char D_00152030[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_0013A0F8();
extern s32 func_0013A150_001350A8(void *, char *, ...);
extern void func_00135FD8();
extern u32 func_00136010();
extern void func_00134FD8();
extern s32 func_00135C60();
extern s32 func_00135E88();
extern s32 func_00135FF0();
extern s32 func_00136080();
extern s32 func_001360A8();


typedef struct {
    u8 pad0[0x1C0];
    s32 f1C0;
    u8 pad1C4[0x828 - 0x1C4];
    s32 f828;
} Ctx_1352E0;



typedef struct {
    s32 f0;
    u8 pad4[0xA8 - 4];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    u8 padC0[0xE8 - 0xC0];
    s32 fE8;
    u32 fEC;
    u8 padF0[0x184 - 0xF0];
    s32 f184;
    u8 pad188[0x834 - 0x188];
    s32 f834;
    u8 pad838[0x858 - 0x838];
    s32 f858;
    u8 pad85C[0x878 - 0x85C];
    s32 f878;
} C_1353A8;

typedef struct {
    u8 pad0[0x40];
    C_1353A8 *x40;
} O_1353A8;



typedef struct Rec_00135560 {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ long v18;
    /* 0x20 */ long v20;
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 f2C;
    /* 0x30 */ s32 f30;
    /* 0x34 */ s32 f34;
    /* 0x38 */ s32 f38;
    /* 0x3C */ s32 f3C;
    /* 0x40 */ s32 f40;
    /* 0x44 */ s32 f44;
    /* 0x48 */ s32 f48;
    /* 0x4C */ s32 f4C;
    /* 0x50 */ s32 f50;
    /* 0x54 */ s32 f54;
    /* 0x58 */ s32 f58;
    /* 0x5C */ s32 f5C;
    /* 0x60 */ s32 f60;
} Rec_00135560;


typedef struct Obj_00135560 {
    /* 0x000 */ u8 pad0[0xB4];
    /* 0x0B4 */ s32 cntA;
    /* 0x0B8 */ s32 cntB;
    /* 0x0BC */ u8 pad1[0xFC - 0xBC];
    /* 0x0FC */ s32 flagFC;
    /* 0x100 */ u8 pad2[0x14C - 0x100];
    /* 0x14C */ s32 f14C;
    /* 0x150 */ u8 pad3[0x158 - 0x150];
    /* 0x158 */ s32 f158;
    /* 0x15C */ s32 f15C;
    /* 0x160 */ s32 mode;
    /* 0x164 */ u8 pad4[0x184 - 0x164];
    /* 0x184 */ s32 type;
    /* 0x188 */ s32 f188;
    /* 0x18C */ u8 pad5[0x194 - 0x18C];
    /* 0x194 */ s32 f194;
    /* 0x198 */ s32 f198;
    /* 0x19C */ s32 f19C;
    /* 0x1A0 */ s32 f1A0;
    /* 0x1A4 */ s32 f1A4;
    /* 0x1A8 */ s32 f1A8;
    /* 0x1AC */ s32 f1AC;
    /* 0x1B0 */ s32 f1B0;
    /* 0x1B4 */ s32 flag1B4;
    /* 0x1B8 */ s32 flag1B8;
    /* 0x1BC */ u8 pad6[0x1C8 - 0x1BC];
    /* 0x1C8 */ Rec_00135560 *r1C8;
    /* 0x1CC */ Rec_00135560 *r1CC;
    /* 0x1D0 */ Rec_00135560 *r1D0;
    /* 0x1D4 */ Rec_00135560 *r1D4;
    /* 0x1D8 */ Rec_00135560 *r1D8;
    /* 0x1DC */ Rec_00135560 *r1DC;
    /* 0x1E0 */ Rec_00135560 *r1E0;
    /* 0x1E4 */ Rec_00135560 *r1E4;
    /* 0x1E8 */ Rec_00135560 *r1E8;
    /* 0x1EC */ Rec_00135560 *r1EC;
    /* 0x1F0 */ Rec_00135560 *r1F0;
    /* 0x1F4 */ Rec_00135560 *r1F4;
    /* 0x1F8 */ u8 pad7[0x838 - 0x1F8];
    /* 0x838 */ long v838;
    /* 0x840 */ long v840;
} Obj_00135560;



typedef struct Ctx_135818 {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    u8 padC[0x18 - 0xC];
    s32 (*fn)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 fC0;
    u8 padC4[0x128 - 0xC4];
    s32 f128;
    s32 pad12C;
    s32 f130;
    u8 pad134[0x184 - 0x134];
    s32 f184;
    u8 pad188[0x878 - 0x188];
    s32 f878;
} Ctx_135818;

typedef struct S_135818 {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40 - 0xC];
    Ctx_135818 *ctx;
} S_135818;




typedef struct Ctx_135988 {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x18 - 0xC];
    s32 (*fn)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 fC0;
    u8 padC4[0xE8 - 0xC4];
    s32 fE8;
    u8 padEC[0x128 - 0xEC];
    s32 f128;
    s32 pad12C;
    s32 f130;
    u8 pad134[0x184 - 0x134];
    s32 f184;
    u8 pad188[0x878 - 0x188];
    s32 f878;
} Ctx_135988;
typedef struct S_135988 {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40 - 0xC];
    Ctx_135988 *ctx;
} S_135988;

s32 func_00141EC8(S_135988 *s, s32 b, s32 c) {
    extern s32 func_00142448(Ctx_135988 *);
    extern s32 func_00141148(Ctx_135988 *);
    extern s32 func_00142F80(S_135988 *);
    extern void func_00143040(Ctx_135988 *, s32, s32);
    Ctx_135988 *ctx = s->ctx;
    s32 r19 = 0;
    s32 r20;
    s32 want;
    s32 loc[8];

    ctx->f130 = 0;
    if (c == -1 || b < c) {
        r19 = 1;
    }
    if (ctx->f8 == 0) {
        s->f8 = 0;
        ctx->f8 = 1;
    }
    if (func_00141AA0((Obj_00135560 *)ctx, 0) != 0 && r19 != 0) {
        func_00142448(ctx);
    }
    if (ctx->f878 != 0) {
        return 0;
    }
    ctx->f130 = 1;
    if (func_00141148(ctx) == 0) {
        func_00142F80(s);
        ctx->f0 = 1;
        return 0;
    }
    want = (ctx->fE8 ^ 1) != 0 ? 1 : 2;
    if (ctx->f184 != want) {
        return -1;
    }
    {
        s32 t = 0;
        if (func_00141AA0((Obj_00135560 *)ctx, 1) != 0) {
            t = 1;
        }
        r20 = 0;
        if (t != 0 && r19 != 0) {
            if (func_00142448(ctx) != 0) {
                r20 = 1;
            }
        }
    }
    if (ctx->f878 != 0) {
        return 0;
    }
    func_00143040(ctx, ctx->f128, ctx->f4);
    ctx->f130 = 0;
    s->f8 = ctx->f128 - ctx->fC0;
    ctx->f128 += 1;
    ctx->f4 += 1;
    if (r19 == 0) {
        loc[0] = 1;
        if (s != 0) {
            Ctx_135988 *t = s->ctx;
            if (t != 0) {
                s32 (*fn)(void *, s32 *, s32) = t->fn;
                if (fn != 0) {
                    s32 old;
                    s32 cur;
                    s32 r;
                    old = (s32)CpuSwapGp((void *)t->gp);
                    r = fn(s, loc, *(s32 *)((u8 *)t + loc[0] * 12 + 0x10));
                    cur = (s32)CpuSwapGp((void *)old);
                }
            }
        }
    }
    return r20;
}
