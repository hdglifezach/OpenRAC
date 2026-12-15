/* cflags: @ee29 @eeas -O2 -G0 */
/* NOTE: UYA twin func_00134110; port trimmed, duplicate inner extern func_0013EDC8 removed; EXACT with the real ee-as on the VPS (vpscheck.sh); eeas_win says 688 vs 684 B */
#include "common.h"


extern s32 func_0012D420(void);
extern void func_0012D470(void);
int func_0013EDC8(void *s, int n);
extern s32 func_00146638();
typedef struct {
    u8 pad0[0xE8];
    s32 xE8;            
    u8 padEC[0x134 - 0xEC];
    u32 x134;           
    s32 x138;           
    u8 pad13C[0x144 - 0x13C];
    u32 x144;           
    u32 x148;           
    u8 pad14C[0x828 - 0x14C];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
    u8 pad858[0x868 - 0x858];
    void *x868;         
} S_134110;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_134110;
static __inline__ void cmd_134110(S_134110 *p, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    p->x82C = cmd & 0xF0000000;
    if (p->x82C == 0x20000000 || p->x82C == 0x30000000 || p->x82C == 0x40000000) {
        p->x828 = 0;
    } else {
        p->x828 = 1;
    }
}
static __inline__ void defmat_134110(S_134110 *p, u8 *mat, u32 cmd) {
    extern s32 func_00142290();
    extern void func_00141108();
    Cb_134110 cb;
    s32 r;

    cb.type = 2;
    func_00142290(p->x868, &cb);
    func_00141108(p);
    *(volatile u32 *)0x10002000 = 0;
    func_00141108(p);
    r = func_0012D420();
    *(volatile u32 *)0x1000B410 = (u32)mat & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 4;
    *(volatile u32 *)0x1000B400 = 0x101;
    if (r) {
        func_0012D470();
    }
    cmd_134110(p, cmd);
    func_00141108(p);
    cb.type = 3;
    func_00142290(p->x868, &cb);
}

void func_00140650(S_134110 *p) {
    extern void func_00141108();
    extern void func_00140F38();
    extern void func_00140338();
    extern char D_00195360[];
    extern u8 D_00167D00[];
    extern u8 D_00167D40[];
    u32 v;

    p->xE8 = 0;
    v = func_0013EDC8(p, 32);
    p->x134 = v >> 20;
    p->x138 = (v >> 8) & 0xFFF;
    if (p->x138 > 2800) {
        func_00146638(p, D_00195360);
    }
    v = func_0013EDC8(p, 30);
    p->x144 = v >> 12;
    p->x148 = (v >> 1) & 0x3FF;
    if ((p->x850 = func_0013EDC8(p, 1)) != 0) {
        func_00141108(p);
        cmd_134110(p, 0x50000000);
        func_00141108(p);
    } else {
        defmat_134110(p, D_00167D00, 0x50000000);
    }
    if ((p->x854 = func_0013EDC8(p, 1)) != 0) {
        func_00141108(p);
        cmd_134110(p, 0x58000000);
        func_00141108(p);
    } else {
        defmat_134110(p, D_00167D40, 0x58000000);
    }
    func_00140F38(p);
    func_00140338(p->x868);
}
