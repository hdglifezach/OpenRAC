/* cflags: @ee29 -O2 -G0 */
#include "common.h"


/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 1301D8.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u8 pad0[0x184];
    int f184;
    int f188;
} S_130210;
typedef struct {
    int f0;
    u8 pad4[0x10 - 4];
    int f10;
} Pic_130AA0;
typedef struct {
    int f0;
    int pad4;
    int f8;
    int fC;
    int f10;
    u8 pad14[0x140 - 0x14];
} Blk_130AA0;
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x184 - 0x140];
    int f184;
    u8 pad188[0x1D0 - 0x188];
    Pic_130AA0 *f1D0;
    u8 pad1D4[0x1E0 - 0x1D4];
    Pic_130AA0 *f1E0;
    u8 pad1E4[0x1F0 - 0x1E4];
    Pic_130AA0 *f1F0;
    u8 pad1F4[0x6C8 - 0x1F4];
    Blk_130AA0 blk[1];
    u8 pad808[0x820 - 0x808];
    int f820;
} S_130AA0;
extern char D_00151CF0[];
void func_0013A150(void *s, char *fmt, int x);
void func_00130398(S_130AA0 *s, int x, int y, int flags, int mode, int *mv, int *fs, int *dmvec);
void func_00132D48();

typedef struct {
    s32 x00;                        
    s32 x04;                        
    u8 pad08[0x28 - 0x08];
    void (*cbA[4])(void *);         
    void (*cbB[4])(void *);         
    u8 a[4][0x1C];                  
    u8 b[4][0x1C];                  
    s32 x128;                       
    s32 x12C;                       
    s32 x130;                       
    s32 x134;                       
    s32 x138;                       
    s32 x13C;                       
} E_131178;
typedef struct {
    u8 pad0[0x5A0];
    E_131178 e[2];                  
    u8 pad820[0x830 - 0x820];
    s32 x830;                       
} S_131178;




typedef struct {
    u8 pad0[0x13C];
    int f13C;
    int f140;
    u8 pad144[0x184 - 0x144];
    int f184;
    u8 pad188[0x820 - 0x188];
    int f820;
    int f824;
    u8 pad828[0x848 - 0x828];
    int f848;
    int f84C;
    u8 pad850[0x868 - 0x850];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int f878;
} S_131398;






typedef struct {
    u8 pad0[0x12C];
    s32 x12C;
    u8 pad1[0x828 - 0x130];
    s32 x828;
    u32 x82C;
    u8 pad2[0x848 - 0x830];
    s32 x848;
    s32 x84C;
} S_131908;



typedef struct {
    s32 x;
    s32 y;
} Mv_131D30;



typedef struct {
    s32 f0;
    u8 pad4[0x138 - 4];
    s32 f138;
    u8 pad13C[0x140 - 0x13C];
} Blk_131ED0;


typedef struct {
    u8 pad0[0x12C];
    s32 f12C;
    u8 pad130[0x160 - 0x130];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 f184;
    s32 f188;
    s32 f18C;
    s32 f190;
    u8 pad194[0x1C0 - 0x194];
    s32 f1C0;
    s32 f1C4;
    u8 pad1C8[0x5A4 - 0x1C8];
    Blk_131ED0 blk[1];
    u8 pad6E4[0x820 - 0x6E4];
    s32 f820;
    s32 f824;
    s32 f828;
    s32 f82C;
    u8 pad830[0x848 - 0x830];
    s32 f848;
    s32 f84C;
    u8 pad850[0x858 - 0x850];
    s32 f858;
} S_131ED0;



/* libmpeg: macroblock_address_increment through IPU VDEC; 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;           /* 0x12C */
    u8 pad130[0x828 - 0x130];
    s32 x828;           /* 0x828 */
    s32 x82C;           /* 0x82C */
    u8 pad830[0x848 - 0x830];
    s32 x848;           /* 0x848 */
    s32 x84C;           /* 0x84C */
    u8 pad850[0x858 - 0x850];
    s32 x858;           /* 0x858 */
} S_132428;



typedef struct {
    u8 pad0[0x82C];
    int f82C;
    u8 pad830[0x868 - 0x830];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int f878;
} S_1325A0;



typedef struct {
    u8 pad0[0x82C];
    s32 f82C;
    u8 pad830[0x868 - 0x830];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} S_132708;







extern void func_0013EFD8();
extern long func_0013EC48();

s32 func_0013EEB0(S_132428 *s, s32 n) {
    u8 *p;
    long v;
    volatile s32 *hw;
    p = (u8 *)s;
    if (*(s32 *)(p + 0x828) != 0 || *(s32 *)(p + 0x84C) < n) {
        func_0013EFD8(p);
        hw = (volatile s32 *)0x10002000; *hw = 0x40000000;
        *(s32 *)(p + 0x828) = 0;
        *(s32 *)(p + 0x82C) = 0x40000000;
        v = func_0013EC48(p);
        *(s32 *)(p + 0x848) = (s32)v;
        *(s32 *)(p + 0x84C) = 0x20;
    }
    return (s32)((u32)*(s32 *)(p + 0x848) >> (-n));
}
