/* cflags: @divpad */
#include "common.h"

extern void *func_0048A970(u32 arg0);

typedef struct { u8 pad[7]; u8 flags; u8 pad2[0x20]; f32 f28; f32 f2C; } Rec;

// Set a record's value and its reciprocal, raise bit 3 of its flags.
s32 func_0048A2F8(s32 unused, u32 id, f32 value) {
    s32 result = 0;
    Rec *r = func_0048A970(id);
    if (r != 0) {
        u8 fl = r->flags;
        result = 1;
        r->f28 = value;
        r->f2C = 1.0f / value;
        r->flags = fl | 8;
    }
    return result;
}
