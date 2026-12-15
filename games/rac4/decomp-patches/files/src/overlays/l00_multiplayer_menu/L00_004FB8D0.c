/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004BFAD0 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


typedef struct S_004BFAD0 {
    u8 pad0[0x54];
    s32 f54;
} S_004BFAD0;
extern S_004BFAD0 D_L39_004648C0;
extern s32 func_L39_004CBF60(void);

void func_L00_004FB8D0(void) {
    s32 r = func_L39_004CBF60();
    if (D_L39_004648C0.f54 == 0) {
        D_L39_004648C0.f54 = r + 0x10;
    }
}
