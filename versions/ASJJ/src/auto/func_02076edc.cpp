/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
};

struct Sub {
    virtual void f0();
};

struct Obj {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    s32 f10;
    u8 pad14[0x24 - 0x14];
    Sub sub;
    u8 pad28[0x44 - 0x28];
    s32 f44;
    s32 f48;
    u8 f4c;
    u8 f4d;
    u16 f4e;
    u16 f50;
};

struct Actor {
    s32 x, y, z;
    u8 pad[0x64 - 0xc];
    u8 dirty;
};

struct Q {
    u8 pad[0x78];
    Actor actor;
};

struct G1 {
    u8 pad[0x6c];
    u8 f6c[0xf4 - 0x6c];
    s32 ff4;
    Q *q;
    s32 ffc;
};

struct G3 {
    volatile u32 flags;
    u8 pad4[0x18 - 4];
    u8 f18[0x44 - 0x18];
    s32 v44[3];
    u8 pad50[0x216c - 0x50];
    s32 sa;
    s32 sb;
    u8 pad216c[0x2f80 - 0x2174];
    u8 f2f78;
};

struct Cam {
    u8 pad[0x27c];
    s32 f27c;
};

extern "C" {
extern G3 *data_0213df5c;
extern G1 *data_0213e0a8;
extern Cam data_02139a94;
extern u8 *data_0213f4b4;

void func_02064fb8(G3 *);
void func_0207e8e0(void *);
void func_020bc52c(u8 *, s32, s32);
void func_0203d0d8(s32);
void func_020736a4(void *);
void func_0205f380(void *);
void func_0207432c(void *);
void func_02087f28(G1 *, s32);
void func_020872cc(G1 *, Q *);
void func_02084494(s32, Q *, s32);
void func_0201d10c(void *);
void func_020269fc(void *);
void func_020117e8(Q *, s32, void *, void *);
void func_02074b40(void *);
void func_02018ac4(void *);
void func_02083378(void *, Q *);
void func_020379e0(void *);
void func_02076958(Obj *, Actor *, s32);
void func_0209b50c(G1 *);
s32 func_02084764(s32);
void func_020530b0(s32);
void func_02053f24(void *);
void func_02052f44(s32);
void func_020801b8(void *, s32);
void func_0205efa0(void *, s32);
void func_02063890(void *, s32);
void func_02073fc4(void *, s32);
void func_02083744(void *, s32);
void func_02076204(Obj *, s32);
void func_02072300(void *);
s32 func_020f59a4(s32, s32);
void func_02072cf0(void *, Fx32, s32);
void func_02075dc0(Obj *);
void func_020d54a8(s32);

static inline int VNe(const s32 *a, s32 *s, const s32 *b) {
    s32 t0, t1, t2;
    if ((t0 = b[0], s[0] = t0, a[0] != t0) || (t1 = b[1], s[1] = t1, a[1] != t1) || (t2 = b[2], s[2] = t2, a[2] != t2)) {
        return 1;
    }
    return 0;
}

void func_02076edc(Obj *o) {
    u8 f[0x110];
    s32 m;
    Q *q;
    s32 st;
    s32 a;
    s32 b;
    s32 t;
    G3 *g;

    st = o->f8;
    m  = o->fc;
    if ((u32) (st - 5) <= 1) {
        if (st == 5) {
            func_02064fb8(data_0213df5c);
        }
    } else {
        func_0207e8e0((u8 *) data_0213df5c + 0x21e4);
    }
    a = 1;
    if (m == 26 || m == 16 || m == 0 || m == 4) {
        a = 2;
    }
    if (m == 9 || m == 5 || m == 19 || m == 2 || m == 21) {
        *(s32 *) (f + 0x0)  = 0x46000;
        *(s32 *) (f + 0x1c) = 0x46000;
        data_02139a94.f27c  = 0x46000;
    } else if (m == 0 || m == 1 || m == 4 || m == 6 || m == 10 || m == 14 || m == 22 || m == 23 || m == 25 || m == 27 ||
               m == 29 || m == 30 || m == 31 || m == 13) {
        *(s32 *) (f + 0x4)  = 0x2a000;
        *(s32 *) (f + 0x20) = 0x2a000;
        data_02139a94.f27c  = 0x2a000;
    } else {
        *(s32 *) (f + 0x8)  = 0x32000;
        *(s32 *) (f + 0x24) = 0x32000;
        data_02139a94.f27c  = 0x32000;
    }
    b = 0x3000;
    switch (m) {
        case 21:
        case 28:
        case 31:
            b = 0x3000;
            break;
        case 0:
        case 1:
        case 9:
            b = 0x6000;
            break;
        case 15:
            b = 0x9000;
            break;
        case 12:
            b = 0x9000;
            break;
        case 2:
        case 3:
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 13:
        case 14:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 24:
        case 25:
        case 26:
        case 27:
        case 29:
        case 30:
        case 32:
            b = 0x14000;
            break;
    }
    func_020bc52c(data_0213f4b4, a, b);
    func_0203d0d8(0);
    *(volatile u16 *) 0x4000008 = (*(volatile u16 *) 0x4000008 & ~3) | 3;
    if (data_0213df5c->flags & 0x100) {
        data_0213df5c->flags &= ~0x100;
        func_020736a4((u8 *) data_0213df5c + 0x4200);
        func_0205f380((u8 *) data_0213df5c + 0x4538);
        func_0207432c((u8 *) data_0213df5c + 0x45ec);
    }
    func_02087f28(data_0213e0a8, m);
    q = data_0213e0a8->q;
    if (o->f8 == 6) {
        s32 *v = data_0213df5c->v44;
        if (VNe(v, (s32 *) (f + 0x34), &q->actor.x)) {
            t                   = v[0];
            *(s32 *) (f + 0x40) = t;
            q->actor.x          = t;
            t                   = v[1];
            *(s32 *) (f + 0x44) = t;
            q->actor.y          = t;
            t                   = v[2];
            *(s32 *) (f + 0x48) = t;
            q->actor.z          = t;
            q->actor.dirty      = 1;
        }
        *(s32 *) (f + 0x10) = 0x4000;
        *(s32 *) (f + 0x2c) = 0x4000;
        t                   = q->actor.y + 0x4000;
        *(s32 *) (f + 0xc)  = t;
        *(s32 *) (f + 0x30) = t;
        *(s32 *) (f + 0xbc) = q->actor.x;
        *(s32 *) (f + 0xc0) = t;
        *(s32 *) (f + 0xc4) = q->actor.z;
        if (VNe((s32 *) (f + 0xbc), (s32 *) (f + 0x4c), &q->actor.x)) {
            t                   = *(s32 *) (f + 0xbc);
            *(s32 *) (f + 0x58) = t;
            q->actor.x          = t;
            t                   = *(s32 *) (f + 0xc0);
            *(s32 *) (f + 0x5c) = t;
            q->actor.y          = t;
            t                   = *(s32 *) (f + 0xc4);
            *(s32 *) (f + 0x60) = t;
            q->actor.z          = t;
            q->actor.dirty      = 1;
        }
        func_020872cc(data_0213e0a8, q);
    } else {
        func_02084494(data_0213e0a8->ffc, q, o->f10);
        func_020872cc(data_0213e0a8, q);
    }
    st = o->f8;
    if (st == 14) {
        func_0201d10c(f + 0x64);
        func_020269fc(f + 0xc8);
        if (o->fc != 14) {
            *(u16 *) (f + 0x94) = 0x6d;
            func_020117e8(q, 3, f + 0x64, 0);
            *(u16 *) (f + 0xe4) = 0x1e;
            *(u16 *) (f + 0xf8) = 0x6c;
            func_020117e8(q, 8, f + 0xc8, 0);
        }
        func_02074b40((u8 *) data_0213df5c + 0x216c);
        func_02018ac4(f + 0xc8);
        func_02018ac4(f + 0x64);
    } else if (st == 15) {
        func_02083378(data_0213df5c->f18, q);
    }
    if (o->fc == 10) {
        func_020379e0(f + 0xa0);
        *(u8 *) (f + 0xb8)  = 1;
        *(s32 *) (f + 0xb0) = 6;
        func_020117e8(q, 0x33, f + 0xa0, 0);
        func_02018ac4(f + 0xa0);
    }
    func_02076958(o, &q->actor, m);
    func_0209b50c(data_0213e0a8);
    func_020530b0(func_02084764(data_0213e0a8->ffc));
    func_02053f24(data_0213e0a8->f6c);
    func_02052f44(func_02084764(data_0213e0a8->ffc));
    g = data_0213df5c;
    if (g->f2f78 != 0) {
        func_020801b8((u8 *) g + 0x21e4, o->fc);
    }
    func_0205efa0((u8 *) data_0213df5c + 0x4538, data_0213e0a8->ff4);
    func_02063890((u8 *) data_0213df5c + 0x4628, data_0213e0a8->ff4);
    func_02073fc4((u8 *) data_0213df5c + 0x45ec, data_0213e0a8->ff4);
    func_02083744(data_0213df5c->f18, data_0213e0a8->ff4);
    o->f4d = 1;
    o->f44 = -1;
    o->f48 = -1;
    o->f4e = 0x2a0;
    o->f50 = 0x2a0;
    func_02076204(o, 1);
    o->f4c = 1;
    func_02072300(&o->sub);
    t                   = data_0213df5c->sb;
    *(s32 *) (f + 0x18) = t;
    *(s32 *) (f + 0x28) = t;
    *(s32 *) (f + 0x14) = func_020f59a4(data_0213df5c->sa, t);
    func_02072cf0(&o->sub, *(Fx32 *) (f + 0x14), 0);
    o->sub.f0();
    if ((u32) (o->f8 - 16) <= 1) {
        func_02075dc0(o);
    }
    if (data_0213df5c->flags & 0x80000) {
        func_020d54a8(0x4e);
        data_0213df5c->flags &= ~0x80000;
    }
}
}
