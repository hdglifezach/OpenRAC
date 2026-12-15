#include "common.h"

extern s32 func_00505B20(s32, s32);
extern void func_00505AD8(s32);
extern s32 func_00506BA8(s32);
extern void func_L00_00737AB0(s32);
extern void func_00430E80(s32);
extern void func_L00_0069C890(s32, f32, f32);
extern void func_L00_0069D408(s32, u32);
extern void func_00505040(s32, s32);
extern void func_00504F68(s32, s32);
extern s32 func_00505DD0(s32, s32);
extern void func_00505B70(s32, s32);

void func_L01_004281E8(s32 arg0, s32 arg1) {
    s32 s3;
    s32 s1;

    s3 = func_00505B20(arg0, arg1);
    func_00505AD8(arg1);
    if (func_00506BA8(0x1D0000) == 0) {
        func_L00_00737AB0(0x1D0000);
        for (s1 = 0; s1 < 20; s1++) {
            s32 s0 = s1 + 0x1D0001;

            func_00430E80(s0);
            func_L00_0069C890(s0, 0.05f, 0.066666506f);
            func_L00_0069D408(s0, 0x80D0D0D0);
            func_00505040(s0, 1);
            func_00504F68(s0, 0);
            func_00505DD0(0x1D0000, s0);
        }
        func_00505B70(4, 0x1D0000);
    }
    func_00505AD8(s3);
}
