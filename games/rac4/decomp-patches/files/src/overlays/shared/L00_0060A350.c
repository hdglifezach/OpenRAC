/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 @divpad */
/* NOTE: UYA twin port: rac3 func_L01_00460EA8 (L01 tier A) via port_full.py + hand fixes: cflags gain @divpad (retail has the two div nops; first compile SIZE 316/320), the sdata int defined in-file at gp slot D_0021E28C (initialised so ps2as makes it gp-relative; real src defines it in data), callees func_L00_005BC980/00607960/005BCFE8 from relocations. */
#include "common.h"

 
#include "vu0.h"
extern s32 func_L00_005BC980(void *);


s32 D_0021E28C = 0;
void func_L00_0060A350(u8 *self) {
    extern s32 func_L00_005BC980(void *);
    extern void func_L00_00607960(u8 *);
    extern f32 func_L00_005BCFE8(f32, f32);
    u8 *vars = self + 0x20;
    s32 ticks, life, alpha;
    f32 angle;
    if (func_L00_005BC980(vars)) {
        func_L00_00607960(self);
        return;
    }
    angle = func_L00_005BCFE8(*(f32 *)(vars + 0xC), *(f32 *)(vars + 8));
    *(f32 *)(vars + 0xC) = angle;
    self[8] = (s32)(angle * 128.0f / 3.1415927f) - 128;
    ticks = D_0021E28C;
    life = ticks;
    if (*(s32 *)(self + 0x20) > life * 3 / 4) {
        alpha = *(s32 *)(vars + 0x10) * (life - *(s32 *)(self + 0x20)) / (ticks / 4);
    } else if (*(s32 *)(self + 0x20) < ticks / 4) {
        alpha = *(s32 *)(vars + 0x10) * *(s32 *)(self + 0x20) / (ticks / 4);
    } else {
        alpha = *(s32 *)(vars + 0x10);
    }
    *(u32 *)(self + 4) = (alpha << 24) + (self[3] == 0x48 ? 0x4F4F4F : 0x7F7F7F);
}
