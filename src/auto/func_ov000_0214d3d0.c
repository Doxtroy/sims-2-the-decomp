/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef volatile u16 vu16;

typedef struct {
    u16 x;
    u16 y;
} Pt;
typedef struct {
    u16 a;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 x, y, w, h;
} Quad;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 held : 1;
    u8 b3 : 1;
    u8 trig : 1;
    u8 rel : 1;
    u8 b6 : 2;
    u8 pad1[0x29];
    u16 x;
    u16 y;
} Touch;

typedef struct {
    u8 x0, x1, x2, x3, x4, x5;
    u16 x6;
    u8 pad8[0x18];
} Def;

typedef struct {
    void *model;
    void *pal;
    s32 f8;
    u16 t;
    u8 id;
    u8 flag;
} Ent;

typedef struct {
    u8 pad0[0x28];
    Ent ent[3];
    u8 pad58[0x120 - 0x58];
    u8 buf[0xc000];
    u8 c120[0xc9e0 - 0xc120];
    u8 padc9e0[0xc9f5 - 0xc9e0];
    u8 c9f5;
    u8 padc9f6[0xca04 - 0xc9f6];
    s32 ca04;
    u8 ca08;
    u8 ca09;
} Obj;

typedef struct {
    Ent *ent;
    Def *def;
    u32 w;
    u32 h;
    u8 *dst;
    s32 src;
    u8 *tmp;
    u8 f1c;
    u8 f1d;
} Ctx;

extern Touch *data_0213d95c;
extern s32 data_027e0000;
extern u8 data_ov000_0214e9bc[];
extern u8 data_ov000_0214e994[];
extern u8 data_ov000_0214eb60[4];
extern u16 data_ov000_0214e968;
extern Def data_ov000_0214ebd8[];

s32 func_0204f700(Touch *, Pt, void *, s32, s32 *);
void func_0203de9c(U16One, s32, s32, s32, s32, s32, s32, U16Pair, Quad, s32);
void func_0203d208(s32, U16One);
s32 func_020d59bc(s32);
void func_0203d078(s32);
void func_020d5604(s32);
s32 func_0204f988(Touch *, u8 *, u8 *);
void func_0203c234(s32, s32, s32);
void func_ov000_0214a4f0(Obj *, s32, s32, s32, s32);
void func_ov000_02149e70(Obj *, s32, s32, Quad);
void func_02046384(void *, s32, s32);
void func_ov000_02149b40(Obj *, Ctx *);
void func_ov000_0214a2a0(Obj *, s32, s32);
void func_ov000_0214a370(Obj *, s32, s32);

static inline void Redraw(Obj *o, Quad r) {
    s32 x, y;
    s32 x0 = r.x >> 3;
    s32 y0 = r.y >> 3;
    s32 w  = (r.w + 7) >> 3;
    s32 h  = (r.h + 7) >> 3;
    for (y = 0; y <= h; y++) {
        for (x = 0; x <= w; x++) {
            func_ov000_0214a370(o, x0 + x, y0 + y);
        }
    }
}

static inline Quad DefRect(Def *d) {
    Quad q;
    q.x = d->x0 - d->x2;
    q.y = d->x1 - d->x3;
    q.w = d->x4;
    q.h = d->x5;
    return q;
}

void func_ov000_0214d3d0(Obj *o) {
    u8 st[2];
    u8 en[2];
    u16 c;
    Touch *t;
    Pt p;
    s32 sel;
    Quad rect;
    Quad q;
    Quad q2;
    s32 x0, y0, x1, y1;
    s32 i;
    Ctx ctx;
    Ent *e;
    Def *d;
    u32 h;

    t = data_0213d95c;
    if (t->trig) {
        p.x = t->x;
        p.y = t->y;
        if (func_0204f700(t, p, data_ov000_0214e9bc, 3, &sel) == 0 &&
            func_0204f700(data_0213d95c, p, data_ov000_0214e994, 2, &sel) == 0) {
            o->c9f5 = 1;
            o->ca08 = 0;
            q       = *(Quad *) data_ov000_0214eb60;
            q.y     = o->ca08 * 25;
            func_0203de9c((c = data_ov000_0214e968, *(U16One *) &c), 0x225, 1, 0, 0, 0, 0, (U16Pair) {0, 0}, q, 5);
            *(vu16 *) ((data_027e0000 << 12) + 0x4000010) = 0x60 - data_0213d95c->x;
            *(vu16 *) ((data_027e0000 << 12) + 0x4000012) = 0xbd - data_0213d95c->y;
            func_0203d208(0, *(U16One *) &c);
            o->ca04 = func_020d59bc(0x30);
        }
    } else if (t->rel && o->c9f5 == 1) {
        o->c9f5 = 0;
        func_0203d078(0);
        func_020d5604(o->ca04);
    }
    if (o->c9f5 == 1) {
        if (func_0204f988(data_0213d95c, st, en) == 0) {
            t     = data_0213d95c;
            st[0] = t->x;
            st[1] = t->y;
            en[0] = st[0];
            en[1] = st[1];
        }
        o->ca09++;
        if (o->ca09 >= 6) {
            o->ca09 = 0;
        }
        q2   = *(Quad *) data_ov000_0214eb60;
        q2.y = o->ca09 * 25;
        func_0203de9c(*(U16One *) &data_ov000_0214e968, 0x225, 1, 0, 0, 0, 0, (U16Pair) {0, 0}, q2, 5);
        func_0203c234(0, 0x60 - en[0], 0xbd - en[1]);
        func_ov000_0214a4f0(o, st[0], st[1], en[0], en[1]);
        if (st[0] < en[0]) {
            x0 = st[0];
            x1 = en[0];
        } else {
            x0 = en[0];
            x1 = st[0];
        }
        if (st[1] < en[1]) {
            y0 = st[1];
            y1 = en[1];
        } else {
            y0 = en[1];
            y1 = st[1];
        }
        if (x0 >= 2) {
            x0 -= 2;
        } else {
            x0 = 0;
        }
        if (y0 >= 2) {
            y0 -= 2;
        } else {
            y0 = 0;
        }
        if (x1 <= 0xfd) {
            x1 += 2;
        } else {
            x1 = 0xff;
        }
        if (y1 <= 0xfd) {
            y1 += 2;
        } else {
            y1 = 0xff;
        }
        rect.x = x0;
        rect.y = y0;
        rect.w = x1 - x0;
        rect.h = y1 - y0;
        for (i = 0; i < 3; i++) {
            if (o->ent[i].id != 5 && o->ent[i].t < 0xa00) {
                if (o->ent[i].flag != 0) {
                    func_ov000_02149e70(o, i, 1, rect);
                } else {
                    func_ov000_02149e70(o, i, 0, rect);
                    if ((o->ca08 & 3) == i) {
                        e       = &o->ent[i];
                        ctx.ent = e;
                        d       = &data_ov000_0214ebd8[e->id];
                        ctx.def = d;
                        ctx.w   = (u32) d->x4 >> 1;
                        h       = (u32) d->x5 >> 1;
                        ctx.h   = h;
                        ctx.dst = o->buf + ((d->x1 + h - d->x3) << 8);
                        ctx.src = h * d->x4 + e->f8;
                        ctx.tmp = o->c120 + h * 20;
                        ctx.f1c = 0;
                        ctx.f1d = 0;
                        func_02046384(o->c120, 0, d->x5 * 20);
                        func_ov000_02149b40(o, &ctx);
                        o->ent[i].flag = ctx.f1c == 0 ? 1 : 0;
                        if (o->ent[i].flag != 0) {
                            func_ov000_0214a2a0(o, 6, 2);
                            func_ov000_02149e70(o, i, 1, (Quad) {0, 0, 0, 0});
                            Redraw(o, DefRect(&data_ov000_0214ebd8[o->ent[i].id]));
                        }
                    }
                }
            }
        }
        Redraw(o, rect);
    }
    o->ca08++;
}
