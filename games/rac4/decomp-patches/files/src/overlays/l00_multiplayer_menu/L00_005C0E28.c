/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin port: rac3 func_L39_00595020 (L39 tier C) via port_full.py + hand fixes: rac3's *_sda externs replaced by rac4 gp globals D_0021E5B8/BC/BD/C0 defined in-file (initialised, so ps2as makes them gp-relative like retail; real src defines them in data), callee func_L00_005BD910 and D_004EEBB8 from relocations; first compile was SIZE 132/120. */
#include "common.h"

extern u8 D_004EEBB8[];
u8 D_0021E5BC = 0;
u8 D_0021E5BD = 0;
u8 *D_0021E5C0 = 0;
s32 D_0021E5B8 = 0;
extern s32 func_L00_005BD910(void);
void func_L00_005C0E28(void) {
    if (D_004EEBB8[0] == 0xFF) {
        D_004EEBB8[1] = 0xFE;
        D_0021E5BC = 1;
        D_0021E5BD = 0;
    } else if (D_004EEBB8[1] == 0xFF) {
        D_004EEBB8[0] = 0xFE;
        D_0021E5BC = 1;
        D_0021E5BD = 1;
    }
    D_0021E5C0 = &D_004EEBB8[2];
    D_0021E5B8 = func_L00_005BD910();
}
