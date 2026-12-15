#include "common.h"
#include "vu0.h"

extern u8 *func_L01_00446848(vu0_q, vu0_q, s32, u32, f32, f32, f32, f32, f32, f32);

void func_L01_00453320(vu0_q arg0, vu0_q arg1) {
    f32 f20 = 2.0f;
    f32 f21 = 1.0f;
    u8 *v1;

    v1 = func_L01_00446848(arg0, arg1, 0xF, 0x80061827, f20, f20, 3.0f, f21, 1.09f, 1.01f);
    if (v1 != NULL) {
        *(u16 *)(v1 + 0x34) |= 0x800;
    }
    v1 = func_L01_00446848(arg0, arg1, 0x19, 0x7F20557F, f20, 1.2f, 5.0f, f21, 1.025f, 1.015f);
    if (v1 != NULL) {
        *(u16 *)(v1 + 0x34) |= 0x800;
    }
}
