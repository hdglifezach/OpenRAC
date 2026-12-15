/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004CC018 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern s32 func_L00_0051CE60(void *);

s32 func_L00_00507E18(void *arg0) {
    if (func_L00_00500D30(2) != 0) {
        return func_L00_0051CE60(arg0);
    }
    return 0;
}
