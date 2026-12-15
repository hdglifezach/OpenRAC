/* cflags: @ee29 @eeas -O2 -G0 */
/* NOTE: EXACT only via speedup/fixfill.py: tools/eeas_win.py (the @eeas stand-in) does not fill the delay slot after a load with a %lo(sym) offset or `j $reg`; the real ee-as does. Verified by assembling the same compiler .s with a corrected fill. */
#include "common.h"


/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern void *D_15A144;
extern volatile int D_0013F914;
extern volatile int D_00166020;
extern volatile int D_0013F964;
extern int D_15A140;
extern void func_0011EE50(s32);
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_12AC40;
extern volatile int D_0013F920;
extern volatile int D_00165FF4;
extern char D_00151300[];
extern char D_00151310[];
extern char D_00151320[];
extern char D_00151330[];
extern int func_0011EE20();
extern s32 D_0013F924_0012AE20[];
extern s32 D_0013F948_0012AE20[];
extern void func_0012ADC8(void);
extern void func_00121B70();
extern s32 func_00124970(void);
typedef struct { u8 pad[0x24]; s32 x24; } S_12AEA8;
extern void func_0012AC40_0012AEA8(void);
extern s32 func_0012B098(s32);
extern volatile s32 D_00165FE8;
extern s32 D_0013F91C;
extern s32 D_0013F93C;
extern S_12AEA8 D_00167190;
extern char D_001513B8[];
extern char D_001513E0[];
extern u8 D_0013F980[];
extern u8 D_00141480_0012B138[];
extern char D_00151408_0012B138[];
extern s32 func_00122A10(void *);
extern s32 func_0011FC78(s32);
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12B1A8;
extern s32 D_0013F918;
extern s32 D_0013F954;
extern Cd_12B1A8 D_00141480_0012B1A8;
extern char D_00151418[];
extern char D_00151440[];
extern void func_0012AC40_0012B1A8(void);
extern s32 func_00122630_0012B1A8(Cd_12B1A8 *, u32, s32);
typedef struct { u8 pad[0x24]; s32 x24; } S_12B5E8;
extern s32 func_0012B138(s32);
extern void func_00121FE8(s32);
extern void func_00124970_0012B5E8(void);
extern void func_0012AC40_0012B5E8(void);
extern volatile s32 D_0013F92C;
extern S_12B5E8 D_15A390;
extern s32 D_00140B00_0012B5E8[];
extern char D_00151488[];
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x40 - 0x28];
} Cd_12B800;
extern int D_00165FD0;
extern volatile int D_0013F930;
extern int D_0013F940;
extern int D_0013F950;
extern char D_001514A0[];
extern char D_001514C0[];
extern char D_001514D8[];
extern Cd_12B800 D_15A390_0012B800;
extern int D_15A3D0;
extern int D_00141380[];
extern int func_001294F0();
extern int func_00126BC0();
extern int func_0011EE70();
extern int func_00121FE8_0012B800();
extern void func_00129CE0();
extern int func_0012AC40();
extern int func_0012B5E8();
extern int func_00124920();
extern int func_00124970_0012B800();
extern s32 func_00122630(void *, s32, s32);
extern s32 func_0012A718();



typedef struct Cmd_0012BA20 {
    s32 lsn;
    s32 sectors;
    s32 buf;
    u8 mode[3];
    u8 pad_f;
    void *dma;
    void *result;
} Cmd_0012BA20;
extern volatile s32 D_00165FF8;
extern Cmd_0012BA20 D_001660C0;
extern u8 D_001670C0[];
extern s32 D_00167180;
extern char D_00194A30[];
extern char D_00194A48[];

s32 func_00137DD0(s32 lsn, s32 sectors, s32 buf, u8 *mode)
{
    extern s32 func_001373B0();
    extern s32 func_00137258();
    extern void func_00136EB8();
    Cmd_0012BA20 *c = &D_001660C0;
    s32 size;

    if (!(D_00165FF8 & 1)) {
        if (func_001373B0() == 6) {
            return 0;
        }
    }
    if (!func_00137258(4)) {
        return 0;
    }
    c->lsn = lsn;
    c->sectors = sectors;
    c->buf = buf;
    c->mode[0] = mode[0];
    c->mode[1] = mode[1];
    c->mode[2] = mode[2];
    c->dma = D_001670C0;
    c->result = &D_00167180;
    switch (mode[2]) {
    case 1:
        size = sectors * 0x918;
        break;
    case 2:
        size = sectors * 0x924;
        break;
    case 0:
    default:
        size = sectors << 11;
        break;
    }
    D_00167180 = 0;
    if (!(D_00165FF8 & 2)) {
        func_00129CE0(buf, size);
    }
    func_00129CE0(D_001670C0, 0x90);
    func_00129CE0(c, 0x18);
    func_00129CE0(&D_00167180, 4);
    if (D_00165FD0 > 0) {
        func_001294F0(D_00194A30);
    }
    D_00166020 = 1;
    D_00165FF4 = 1;
    if (func_0012A718(&D_00167190, 1, 1, c, 0x18, 0, 0, func_00136EB8, D_001670C0) < 0) {
        D_00166020 = 0;
        D_00165FF4 = 0;
        func_00126BC0(D_00165FE8);
        return 0;
    }
    if (D_00165FD0 > 0) {
        func_001294F0(D_00194A48);
    }
    return 1;
}
