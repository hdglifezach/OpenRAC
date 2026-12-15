#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
extern u8 *func_0046B930(s32 classId, s32 privateSize);
extern void func_0047B9B8(u8 *object, s32 arg1);
extern void func_L41_00445D70(u8 *object);

u8 *func_L41_00445920(Quadword pos, s32 arg1) {
    u8 *object = func_0046B930(0x261E, 0x80);
    if (object != 0) {
        u8 *state = *(u8 **)(object + 0xAC);
        func_0047B9B8(object, 0);
        func_L41_00445D70(object);
        *(Quadword *)(object + 0x10) = pos;
        *(s32 *)(state + 0x40) = arg1;
        *(f32 *)(state + 0x44) = 10.0f;
    }
    return object;
}
