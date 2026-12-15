/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin rac3 (L39 twin of this overlay code, tier C); ported via speedup/port_full.py, manager struct padded 0x3EC->0x408, g+0x38->g+0x3C */
#include "common.h"


 
extern void *D_002233A4;

 
__asm__(".extern D_002233A4, 16");

typedef s32 (*Cmp_006D0990)(void *, void *);

__asm__(".extern D_002233A4, 16");

/* operator new (size, place): declared under g++'s own name for it, so gcc 2.95 knows the result aliases nothing */
extern void *__nw(s32, void *) __asm__("func_0015DB80");
__asm__(".extern D_002233A4, 16");
typedef s32 (*Cmp_006D0F08)(void *, void *);
typedef struct Heap_006D0F08 {
    Cmp_006D0F08 cmp;
    s32 count;
    void **items;
} Heap_006D0F08;
typedef struct Pool_006D0F08 {
    u8 pad0[0xC];
    s32 link;
    u8 pad10[8];
    s32 free;
    u8 *head;
} Pool_006D0F08;
typedef struct Mgr_006D0F08 {
    u8 pad0[0x408];
    u8 active;
    u8 pad3ED[3];
    s32 cur;
    u8 f3F4;
    u8 pad3F5[3];
    s32 f3F8;
    s32 f3FC;
    s32 max;
    Heap_006D0F08 heaps[1];
    u8 pad410[0x41C - 0x410];
    Pool_006D0F08 *pool;
} Mgr_006D0F08;
typedef struct Msg_006D0F08 {
    u8 pad0[0x18];
    s32 type;
    s32 f1C;
    u8 text[0xC8];
    s32 fE8;
    u8 fEC;
} Msg_006D0F08;
typedef struct Obj_006D0F08 {
    u8 pad0[0xC8];
    u8 fC8;
    u8 padC9[3];
    s32 fCC;
    s32 fD0;
} Obj_006D0F08;
extern void func_L00_005C17B0(s32, s32, s32);
extern void func_0011A518(void *, s32, s32);

void func_L00_00769F08(Msg_006D0F08 *arg0) {
    u8 *g = D_002233A4;
    Mgr_006D0F08 *m = *(Mgr_006D0F08 **)(g + 0x3C);
    Heap_006D0F08 *q;
    Heap_006D0F08 *h;
    s32 idx;
    s32 one;
    s32 zero;

    if (!m->active) {
        return;
    }
    if (g[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    idx = m->cur == 0 ? one : zero;
    q = &m->heaps[idx];
    if (arg0->type == 0) {
        if (q->count < m->max) {
            Pool_006D0F08 *pool = m->pool;
            u8 *h = pool->head;
            u8 *p;
            if (h != 0) {
                pool->head = *(u8 **)(h + pool->link);
                pool->free--;
            }
            p = h;
            if (p != 0) {
                Obj_006D0F08 *obj = __nw(0xD4, p);
                s32 i;
                obj->fC8 = 1;
                func_L00_005C17B0((s32)obj, (s32)arg0->text, 0xC8);
                { s32 a = arg0->f1C; s32 b = arg0->fE8; obj->fCC = a; obj->fD0 = b; }
                i = q->count++;
                q->items[i] = obj;
                if (q->cmp != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)q->cmp(q->items[parent], q->items[i])) {
                        void *t = q->items[parent];
                        q->items[parent] = q->items[i];
                        q->items[i] = t;
                        i = parent;
                    }
                }
            }
        }
    } else if (arg0->type == -0x3DE) {
        u8 *gg = g;
        *(s32 *)(gg + 0x10) = 0x23;
        if (*(s32 *)(gg + 0x14) == 0) {
            *(s32 *)(gg + 0x14) = 0x23;
        }
    } else if (arg0->type != 1) {
        if (arg0->fEC != 0) {
            func_0011A518(arg0, 0, 0xF0);
            arg0->fEC = 1;
        } else {
            func_0011A518(arg0, 0, 0xF0);
        }
    } else {
        arg0->fEC = 1;
    }
    if (arg0->fEC == 0) {
        return;
    }
    if (q->cmp != 0 && q->count >= 2) {
        s32 k;
        for (k = q->count - 1; k > 0; k--) {
            void *t = q->items[k];
            q->items[k] = q->items[0];
            q->items[0] = t;
            if (q->cmp != 0) {
                s32 pos = k;
                void *val = q->items[k];
                s32 child = pos * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)q->cmp(q->items[child], q->items[right])) {
                                child = right;
                            }
                            if (q->cmp(val, q->items[child]) == 0) {
                                break;
                            }
                            q->items[pos] = q->items[child];
                            pos = child;
                            child = pos * 2 + 1;
                        }
                    } while (child < 0);
                }
                q->items[pos] = val;
            }
        }
    }
    h = 0;
    if (m->active && m->cur >= 0) {
        h = &m->heaps[m->cur];
    }
    if (h != 0) {
        s32 i;
        for (i = 0; i < h->count; i++) {
            Pool_006D0F08 *pool = m->pool;
            u8 *p = h->items[i];
            *(u8 **)(p + pool->link) = pool->head;
            pool->head = p;
            pool->free++;
        }
        h->count = 0;
    }
    m->cur = idx;
    m->f3FC = m->f3F8;
    m->f3F4 = 0;
}
