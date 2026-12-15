/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004BEDB0 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern s32 (*D_L39_0046481C)(s32 *, s32, s32, char *, s32) __attribute__((section(".data")));

extern s32 func_00127360(void);
extern s64 (*D_00498E20)(void) __attribute__((section(".data")));

s64 func_L00_004FABB0(void) {
    s64 ret;

    if (D_00498E20 == 0) {
        ret = func_00127360();
    } else {
        ret = D_00498E20();
    }
    return ret;
}
