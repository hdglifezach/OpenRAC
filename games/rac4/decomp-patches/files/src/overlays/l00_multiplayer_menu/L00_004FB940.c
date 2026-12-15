/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004BFB40 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern u32 func_L39_004C2468(void);
extern u32 func_L39_004C1C10(void);

u32 func_L00_004FB940(void) {
    u32 n = func_L39_004C2468();
    return n + func_L39_004C1C10();
}
