/* cflags: @ee296 @eeas -O2 -G0 */
/* NOTE: UYA twin port: rac3 func_L39_004D7658 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern u8 D_004889E4[];
extern s32 func_L00_00509438(void *, void *, void *, void *, void *);

s32 func_L00_00513458(void *a0)
{
    u8 *b = D_004889E4;
    s32 r = func_L00_00509438(b, b + 0x10000, b + 0x10130, a0, b + 0x10100);

    if (r >= 0) {
        r = 0x90;
    }
    return r;
}
