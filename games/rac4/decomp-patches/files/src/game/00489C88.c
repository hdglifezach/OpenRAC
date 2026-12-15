/* cflags: -O2 -G8 */
#include "common.h"

void func_00489C88(s32 a, long l) {
    s16 *p = (s16 *)(u32)l;
    if (p != 0 && a != 0 && p[5] == 2) {
        p[5] = 3;
    }
}
