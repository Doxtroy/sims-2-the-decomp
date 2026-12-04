/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    u8 a;
    u8 b;
} Ent;

typedef struct Res {
    u8 pad0[2];
    u16 id;
} Res;

typedef struct Sub {
    u8 cnt;
    u8 pad1[2];
    u8 frame;
    u8 pad4[4];
    Res *res;
    u16 id;
    u8 pad0e[2];
    s32 idx;
    s32 base;
} Sub;

typedef struct Obj {
    u8 pad0[4];
    u32 flags;
    u8 pad8[8];
    u32 lo : 28;
    u32 b28 : 1;
    u32 b29 : 1;
    u32 hi : 2;
    u8 pad14[4];
    Sub sub;
    u8 pad30[0x28];
    s32 x;
    s32 y;
} Obj;

Ent *func_0204456c(u16);

void func_0201691c(Obj *o) {
    Sub *s;
    Ent *tbl;
    Ent *p;
    s32 v;
    int loop;
    volatile s32 t0;
    volatile s32 t1;
    volatile s32 t2;
    volatile s32 t3;

    s = &o->sub;
    o->flags &= ~0x400000;
    tbl = func_0204456c(s->id);
    p   = &tbl[s->idx];
    func_0204456c(o->sub.res->id);
    loop = 1;
    do {
        if (p->a < 0xf1) {
            s->frame = p->a;
            loop     = 0;
            s->cnt   = p->b;
        } else {
            switch (p->a) {
                case 0xff:
                    loop = 0;
                    o->flags |= 0x400000;
                    break;
                case 0xfe:
                    loop   = 0;
                    s->cnt = 1;
                    break;
                case 0xfd:
                    o->sub.idx = o->sub.base + p->b;
                    p          = &tbl[s->idx];
                    break;
                case 0xfc:
                    if (o->b28) {
                        v = (s8) -p->b;
                    } else {
                        v = (s8) p->b;
                    }
                    t0 = v << 16;
                    t2 = v << 16;
                    o->x += v << 16;
                    s->idx++;
                    p = &tbl[s->idx];
                    break;
                case 0xfb:
                    if (o->b29) {
                        v = (s8) -p->b;
                    } else {
                        v = (s8) p->b;
                    }
                    t1 = v << 16;
                    t3 = v << 16;
                    o->y += v << 16;
                    s->idx++;
                    p = &tbl[s->idx];
                    break;
                case 0xf6:
                    s->idx++;
                    p = &tbl[s->idx];
                    break;
                case 0xf5:
                    break;
            }
        }
    } while (loop == 1);
}
