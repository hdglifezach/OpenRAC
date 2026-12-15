/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* NOTE: UYA twin port: rac3 func_L39_004CC538 (L39) via speedup/port_full.py; names from relocations vs retail. */
#include "common.h"


extern void func_L00_00508338(void *);

typedef struct { void *f0; void *f4; } S_004CC538;
extern void func_L00_004FAD28(void *);

void func_L00_00508338(void *arg0) {
    S_004CC538 *p = arg0;
    if (p != 0) {
        if (p->f4 != 0) {
            func_L00_004FAD28(p->f4);
        }
        func_L00_004FAD28(p);
    }
}
