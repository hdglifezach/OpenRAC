#include "common.h"

extern s32 D_0021E694;
extern s32 D_0021E698;
f32 D_gp_f = 1.0f;
extern u8 *func_00476690(void);

void func_L00_00693238(void) {
    if (D_0021E694 == 0 && D_0021E698 == 1) {
        u8 *v1 = func_00476690();
        if (v1 != NULL) {
            s32 v0 = (s16)(s32)(*(s32 *)(v1 + 4) * D_gp_f);
            *(s32 *)(v1 + 4) = v0;
            *(f32 *)(v1 + 0) = (f32)v0;
        }
    }
}
