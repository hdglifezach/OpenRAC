/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin port: rac3 func_L39_00692918 (L39 tier C) via port_full.py; rac3 struct layouts re-based to rac4 (net +0x1C, this -0x48.., list/vtable offsets, 0x10 name stride, owner f38->f3C), constants 3/2 -> 4/3 for the widget state; names from relocations. Keeps rac3's FAKEMATCH dead initialiser comment. */
#include "common.h"


__asm__(".extern D_002233A4, 16");

typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} S_006928D0_inner;

typedef struct {
    char pad[0x3C];
    S_006928D0_inner *f38;
} S_006928D0_outer;

extern S_006928D0_outer *D_002233A4;

__asm__(".extern D_002233A4, 16");

typedef struct {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ u8 pad24[0x19C];
    /* 0x1C0 */ s32 unk1C0;
} Item_00692918;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 count;
    /* 0x8 */ Item_00692918 **items;
} List_00692918;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u8 pad4[0x4F4];
    /* 0x4F8 */ u8 unk4DC;
    /* 0x4FC */ s32 unk4E0;
    /* 0x500 */ u8 unk4E4;
    /* 0x504 */ s32 unk4E8;
    /* 0x508 */ s32 unk4EC;
    /* 0x50C */ s32 unk4F0;
    /* 0x510 */ List_00692918 lists[1];
} Net_00692918;

typedef struct Widget_00692918 Widget_00692918;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ void (*unk1C)(Widget_00692918 *, s32, s32);
    /* 0x24 */ u8 pad20[0x80 - 0x24];
    /* 0x80 */ void (*unk6C)(Widget_00692918 *, s32, char **);
    /* 0x84 */ u8 pad70[0xA4 - 0x84];
    /* 0xA4 */ void (*unk88)(Widget_00692918 *, s32);
    /* 0xA8 */ s32 (*unk8C)(Widget_00692918 *);
} WidgetVtbl_00692918;

struct Widget_00692918 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0x50];
    /* 0x58 */ WidgetVtbl_00692918 *vtbl;
};

typedef struct {
    /* 0x000 */ u8 pad0[0xB4];
    /* 0x0B4 */ Widget_00692918 *unk110;
    /* 0x0B8 */ u8 pad114[0x260 - 0xB8];
    /* 0x260 */ s32 unk2A8;
    /* 0x264 */ u8 unk2AC;
    /* 0x265 */ u8 unk2AD;
    /* 0x268 */ s32 unk2B0;
    /* 0x26C */ s32 unk2B4[16];
    /* 0x2AC */ char unk2F4[16][0x10];
    /* 0x3AC */ u8 pad4F4[5];
    /* 0x3B1 */ u8 unk4F9;
    /* 0x3B2 */ u8 pad4FA[0x4FD - 0x3B2];
    /* 0x4FD */ u8 unk745;
} S_00692918;

/* No prototypes: func_L39_00692C38, later in the file, declares both with its own Net type. */
extern void func_L00_0076B4E8();
extern char *func_L00_0076C1F0();
extern void *func_0011A9EC(void *, void *);
extern s32 func_0011AB04(char *);
extern void func_L00_005C17B0(char *, char *, s32);

void func_L00_0071FD40(S_00692918 *this) {
    char *names[16];
    char bufs[16][0x50];
    Net_00692918 *net = (Net_00692918 *)D_002233A4->f38;
    List_00692918 *list;
    /* Dead initialiser: count is set again from list->count below before anything reads it. Jump turns
     * the ?: into `count = 0; if (net->unk4E8 != 0) count = net->unk4F0;` (the load may trap, so no
     * conditional set) and flow deletes both stores, so retail keeps no trace of it, but the test's branch
     * stays until flow2 with nothing left to skip. Its load (->unk4E8, read nowhere else) lives one insn:
     * local-alloc takes it first and, for -fschedule-insns2, keeps $v0 for it from the insn before, the
     * ->f38 load, where D_002233A4's value dies; that value then gets $v1, as in retail. Flow2 deletes
     * the branch (its only successor is the next block) and the load but keeps the label, so sched2
     * schedules the saves with the ->f38 load apart from the unk2AC test (lbu, li 1), as in retail; jump2
     * then deletes the label and reorg fills the bne delay slot with the ->f38 load, which `li $v0,1` no
     * longer blocks. Without the test: 11 (the saves schedule as in func_L39_00692C38); an empty do-while
     * gives the same two blocks but its loop note aligns the next label (one nop); a test without a load
     * (net != 0): 6, D_002233A4 in $v0. Precedent: func_L05_0032A4D8 (src/levels/shared/L05_0032A4D8.c,
     * `f32 sp = (f < 20.0f) ? f : 20.0f;`, a dead ?: initialiser whose branch and compare go after
     * reload), after rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c. */
    /* FAKEMATCH: dead ?: initialiser of count (overwritten before any read); its test and load steer register choice and the sched2 block split of the prologue, then flow2 deletes them */
    s32 count = (net->unk4E8 != 0) ? net->unk4F0 : 0;
    s32 cur;
    s32 sel;
    s32 i;
    s32 j;
    s32 old;
    s32 id;

    if (this->unk2AC == 1) {
        if (net->unk4E4 != 0) {
            return;
        }
        if (this->unk2AD == 0 && this->unk4F9 == 0 && this->unk745 == 0) {
            func_L00_0076B4E8(net, 0, 0);
            this->unk2AD = 1;
            this->unk2A8 = net->unk4EC;
            this->unk2AC = 0;
        }
    }
    if (net->unk4E4 != 0) {
        return;
    }
    if (this->unk2AD == 0) {
        return;
    }
    if (net->unk4EC == this->unk2A8) {
        return;
    }
    list = 0;
    if (net->unk4DC != 0 && net->unk4E0 >= 0) {
        list = &net->lists[net->unk4E0];
    }
    this->unk2AD = 0;
    if (this->unk2AC == 1 && net->unk4E4 == 0) {
        func_L00_0076B4E8(net, 0, 0);
        id = net->unk4EC;
        this->unk2A8 = id;
        this->unk2AC = 0;
    }
    if (list == 0) {
        return;
    }
    id = net->unk4EC;
    if (id == this->unk2A8) {
        return;
    }
    cur = -1;
    this->unk2A8 = id;
    count = list->count;
    this->unk2B0 = 0;
    sel = 0;
    old = this->unk110->vtbl->unk8C(this->unk110);
    if (old != -1) {
        cur = this->unk2B4[old];
    }
    for (i = 0; i < count && this->unk2B0 < 16; i++) {
        Item_00692918 *item = list->items[i];
        char *name;

        if (item->unk1C == net->unk0) {
            this->unk2B4[this->unk2B0] = item->unk1C0;
            name = func_L00_0076C1F0(net, item->unk20, item->unk20);
            func_0011A9EC(this->unk2F4[this->unk2B0], name + 0x20);
            names[this->unk2B0] = this->unk2F4[this->unk2B0];
            if (cur == this->unk2B4[this->unk2B0]) {
                sel = this->unk2B0;
            }
            this->unk2B0++;
        }
    }
    for (j = 0; j < this->unk2B0; j++) {
        func_L00_005C17B0(bufs[j], names[j], func_0011AB04(names[j]));
        names[j] = bufs[j];
    }
    this->unk110->vtbl->unk6C(this->unk110, this->unk2B0, names);
    this->unk110->vtbl->unk88(this->unk110, sel);
    if (this->unk2B0 > 0) {
        if (this->unk110->unk4 < 4) {
            this->unk110->vtbl->unk1C(this->unk110, 4, 0);
        }
    } else {
        if (this->unk110->unk4 >= 4) {
            this->unk110->vtbl->unk1C(this->unk110, 3, 0);
        }
    }
}
