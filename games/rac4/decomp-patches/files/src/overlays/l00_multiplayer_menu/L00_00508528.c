/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004CC728 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


typedef struct S_004CC728 S_004CC728;
typedef struct { u8 pad[8]; void (*fn)(S_004CC728 *); } V_004CC728;
struct S_004CC728 { u8 pad[8]; V_004CC728 *vt; };
extern s32 func_L00_004FE2C8(S_004CC728 *);

s32 func_L00_00508528(S_004CC728 *arg0) {
    if (func_L00_004FE2C8(arg0) == 0) {
        return 0;
    }
    arg0->vt->fn(arg0);
    return 1;
}
