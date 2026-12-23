/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 w[9];
} B36;
typedef struct {
    s32 a;
    s32 b;
    B36 c;
    s32 x2c;
    u16 h30;
    u16 h32;
    u8 b34;
    u8 b35;
    u8 b36;
    s32 x38;
    u16 h3c;
    s32 x40;
    u8 b44;
    s32 x48;
} E;

typedef struct {
    s32 id;
    s32 y;
    s32 h;
    u8 flag;
} Ent;

struct Spr {
    u8 pad0[4];
    u32 flags;
    inline void SetVisible(bool on) {
        if (on) {
            flags |= 1;
        } else {
            flags &= ~1;
        }
    }
};

typedef struct {
    u8 pad0[0x18];
    Ent ents[44];
    s32 lines[136];
    Spr *up;
    Spr *down;
    u8 pad500[0xc];
    s32 count;
    s32 total;
    s32 sel;
    s32 top;
    u8 pad51c[0x10];
    s32 pos;
    s32 target;
    u8 buf[0x100];
} Obj;

extern "C" {
extern u8 *data_0213e2f4;
extern Ent data_021322fc;
s32 func_020779d0(u8 *, s32);
s32 func_020779b4(u8 *, s32);
s32 func_020775f0(u8 *, s32);
u8 *func_020521e0(s32);
s32 func_02051690(u8 *, s32);
void func_02061d74(void *a, void *b);
void func_02061cfc(void *a, void *b);
void func_02050a78(u8 *, s32);
u8 *func_020d91e4(E *, u8 *, u8 *);
u16 *func_0208af58(s32);
void func_02051908(u8 *, u8 *);
void func_0203c24c(s32, s32);
void func_0206e85c(Obj *, s32);
void func_0206e66c(Obj *);
void func_0206eb24(Obj *o);
}

static inline void AddA(Obj *o, s32 id, s32 n) {
    Ent e = data_021322fc;
    Ent *d;
    s32 j;
    e.id    = id;
    e.y     = o->total;
    e.h     = n;
    d       = &o->ents[o->count];
    d->id   = e.id;
    d->y    = e.y;
    d->h    = e.h;
    d->flag = e.flag;
    for (j = o->total; j < o->total + n; j++) {
        o->lines[j] = o->count;
    }
    o->count++;
    o->total += n;
}

static inline void AddB(Obj *o, s32 id, s32 n) {
    Ent e = {0};
    Ent *d;
    s32 j;
    e.id    = id;
    e.y     = o->total;
    e.h     = n;
    d       = &o->ents[o->count];
    d->id   = e.id;
    d->y    = e.y;
    d->h    = e.h;
    d->flag = e.flag;
    for (j = o->total; j < o->total + n; j++) {
        o->lines[j] = o->count;
    }
    o->count++;
    o->total += n;
}

static inline s32 Format(Obj *o, E *loc) {
    u8 buf[0x40];
    func_02050a78(func_020521e0(loc->h30 + 0x143), 0);
    func_02050a78(func_020521e0(loc->h32 + 0x43), 1);
    func_02050a78(func_020d91e4(loc, buf, func_020521e0(0xB4)), 2);
    if (loc->h3c < 0x14B) {
        func_02050a78(func_020521e0(func_0208af58(loc->h3c)[4]), 3);
    }
    func_02051908(func_020521e0(loc->x48), o->buf);
    return func_02051690(o->buf, 0x98);
}

void func_0206eb24(Obj *o) {
    volatile s32 w[13];
    E loc;
    s32 k;
    u8 *src;
    u8 *g;
    u8 *p;
    s32 i;
    s32 max;
    s32 last;
    s32 cur;

    g        = data_0213e2f4;
    p        = g + 0x2F78;
    o->count = 0;
    o->total = 0;
    for (i = 0; i < 0x22; i++) {
        if (func_020779d0(p, i) != 0 && func_020779b4(p, i) == 0) {
            AddA(o, i, func_02051690(func_020521e0(func_020775f0(p, i)), 0x98));
        }
    }
    for (k = 0; k < 10; k++) {
        src = g + 0x2BE8 + (k & 0xFF) * 0x4C;
        func_02061d74(&loc.a, src);
        func_02061d74(&loc.b, src + 4);
        func_02061cfc(&loc.c, src + 8);
        loc.x2c = *(s32 *) (src + 0x2c);
        loc.h30 = *(u16 *) (src + 0x30);
        loc.h32 = *(u16 *) (src + 0x32);
        loc.b34 = src[0x34];
        loc.b35 = src[0x35];
        loc.b36 = src[0x36];
        loc.x38 = *(s32 *) (src + 0x38);
        loc.h3c = *(u16 *) (src + 0x3c);
        loc.x40 = *(s32 *) (src + 0x40);
        loc.b44 = src[0x44];
        loc.x48 = *(s32 *) (src + 0x48);
        if (loc.b35 != 0 && loc.b44 != 0 && loc.x48 >= 0) {
            AddB(o, k, Format(o, &loc));
        }
    }
    if (o->sel >= o->count) {
        o->sel = o->count - 1;
    }
    if (o->sel >= 0) {
        Ent *e = &o->ents[o->sel];
        if (o->top + 7 < e->y + e->h) {
            o->top = e->y + e->h - 6;
        }
        if (e->y < o->top) {
            o->top = e->y;
        }
    }
    last = -1;
    if (o->top < 0) {
        o->top = 0;
    }
    max   = o->target;
    w[11] = max;
    w[2]  = max;
    if (o->pos < max) {
        w[0]   = 0x4000;
        w[3]   = 0x4000;
        o->pos = o->pos + 0x4000;
        max    = o->target;
        w[10]  = max;
        w[4]   = max;
        if (o->pos > max) {
            w[5]   = max;
            o->pos = max;
        }
    } else {
        w[6] = max;
        if (o->pos > max) {
            w[1]   = 0x4000;
            w[7]   = 0x4000;
            o->pos = o->pos - 0x4000;
            max    = o->target;
            w[12]  = max;
            w[8]   = max;
            if (o->pos < max) {
                w[9]   = max;
                o->pos = max;
            }
        }
    }
    func_0203c24c(3, (0 - ((o->pos >> 0xC) + 0x35)) << 0x10);
    func_0203c24c(1, (0 - ((o->pos >> 0xC) + 0x32)) << 0x10);
    for (i = o->top; i < o->top + 7; i++) {
        if (i < 0 || i >= o->total) {
            break;
        }
        cur = o->lines[i];
        if (last != cur) {
            last = cur;
            func_0206e85c(o, cur);
        }
    }
    func_0206e66c(o);
    if (o->sel < 0) {
        o->up->flags &= ~1;
        o->down->flags &= ~1;
        return;
    }
    o->up->SetVisible(o->sel > 0);
    o->down->SetVisible(o->sel < o->count - 1);
}
