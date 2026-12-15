/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin port: rac3 func_L39_004C4F08 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern s32 D_00499700[];

s32 func_L00_00500D08(s64 arg0) {
    D_00499700[0] |= arg0;
    return 1;
}
