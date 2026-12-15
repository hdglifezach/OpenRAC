/* cflags: -O2 */
#include "common.h"

extern s32 D_00222698;
extern void func_004D4CF0(void *);
extern void func_004493E8(s32 *, void (*)(void *), void *);

void func_L10_004D5430(void *arg0, u8 *arg1) {
    u8 *end;

    if (arg1[0x450] != 0) {
        arg1[0x450]--;
        end = arg1 + 0x454;
        arg1 += 0x452;
        do {
            if (*arg1 != 0) {
                (*arg1)--;
            }
            arg1++;
        } while ((s32)arg1 < (s32)end);
    }
    func_004493E8(&D_00222698, func_004D4CF0, arg0);
}
