/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004BFB70 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


 

extern u32 func_L00_004FE268(void);
extern u32 func_L00_004FE270(u32);
extern u32 func_L00_004FDA18(u32);

s32 func_L00_004FB970(u32 n) {
    u32 m = func_L00_004FE268();
    if (n < m) {
        return func_L00_004FE270(n);
    }
    return func_L00_004FDA18(n - m);
}
