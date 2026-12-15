#include "common.h"

extern s32 func_L01_005AE158(u8 *);
extern void func_004E1F90(s32, s32, u8 *);
extern void func_L01_00593D50(u8 *, f32, f32, f32);
extern void func_L00_005F15B8(u8 *);

s32 func_L01_004C45A0(u8 *arg0) {
    if (arg0[0x20] == 2) {
        return 0;
    }
    if (func_L01_005AE158(arg0) != 0) {
        func_004E1F90(2, 0, arg0);
    }
    func_L01_00593D50(arg0, 32.0f, -1.0f, 0.0f);
    func_L00_005F15B8(arg0);
    return 0;
}
