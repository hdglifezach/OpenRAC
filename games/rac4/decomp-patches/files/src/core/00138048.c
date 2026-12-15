/* cflags: @ee29 -O2 -G0 */
/* NOTE: UYA twin func_0012BC98 ported by hand-trimming the port (the harness left conflicting duplicate externs: D_00167B40 etc.); cdtry --no-budget EXACT standalone */
#include "common.h"

extern volatile int D_00166020;
extern volatile s32 D_00165FEC;
extern u8 D_00167B40[];
extern int D_001671C0[];
extern s32 func_0012A718();
extern s32 func_00126BC0(s32);
extern int func_00137558(int n);

int func_00138048(void)
{
    int r;

    if (func_00137558(0x1E) == 0) {
        return 0;
    }
    D_00166020 = 8;
    if (func_0012A718(D_00167B40, 0x16, 0, 0, 0, D_001671C0, 4, 0, 0) < 0) {
        func_00126BC0(D_00165FEC);
        D_00166020 = 0;
        return 0;
    }
    D_00166020 = 0;
    r = *(int *)((u32)D_001671C0 | 0x20000000);
    func_00126BC0(D_00165FEC);
    return r;
}
