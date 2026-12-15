/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004C2978 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

extern s32 func_L00_00526938(s32);
extern void func_L00_00526210(s32);

s32 func_L00_004FE778(s32 *arg0, s32 arg1) {
    s32 p = func_L00_00526938(arg1);
    if (p == 0) {
        func_L00_004F84C8(0x14, 0xD7, 0x804, 0, 0);
        return 0;
    }
    if (*arg0 != 0) {
        func_L00_00526210(*arg0);
    }
    *arg0 = p;
    return 1;
}
