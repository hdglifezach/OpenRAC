/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004BBBA0 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 D_00466804[];

/* method-table call with the "no method" error (siblings: func_L39_004BBBE8); sibling call j func_004BC6C8 = ee-gcc 2.9 library code */
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);

void func_L00_004F79A0(void) {
    if (D_00466804[0] != 0) {
        ((void (*)(void))D_00466804[0])();
    } else {
        func_L00_004F84C8(26, 112, 14, 0, 0);
    }
}
