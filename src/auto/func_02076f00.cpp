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
    u8 pad50[0x2164 - 0x50];
    s32 sa;
    s32 sb;
    u8 pad216c[0x2f78 - 0x216c];
    u8 f2f78;
};

struct Cam {
    u8 pad[0x27c];
    s32 f27c;
};

extern "C" {
extern G3 *data_0213e434;
extern G1 *data_0213e580;
extern Cam data_02139fb4;
extern u8 *data_0213f98c;

void func_02064f18(G3 *);
void func_0207ea00(void *);
void func_020bc9f8(u8 *, s32, s32);
void func_0203d0a4(s32);
void func_020736bc(void *);
void func_0205f278(void *);
void func_02074344(void *);
void func_02088048(G1 *, s32);
void func_020873e4(G1 *, Q *);
void func_020845bc(s32, Q *, s32);
void func_0201d124(void *);
void func_020269b4(void *);
void func_020117e8(Q *, s32, void *, void *);
void func_02074b58(void *);
void func_02018acc(void *);
void func_020834b0(void *, Q *);
void func_020379ac(void *);
void func_0207697c(Obj *, Actor *, s32);
void func_0209b6fc(G1 *);
s32 func_0208488c(s32);
void func_02052ea0(s32);
void func_02053d14(void *);
void func_02052d34(s32);
void func_02080300(void *, s32);
void func_0205ee88(void *, s32);
void func_020637bc(void *, s32);
void func_02073fdc(void *, s32);
void func_0208387c(void *, s32);
void func_02076230(Obj *, s32);
void func_02072310(void *);
s32 func_020f5eb8(s32, s32);
void func_02072d00(void *, Fx32, s32);
void func_02075dec(Obj *);
void func_020d59bc(s32);

static inline int VNe(const s32 *a, s32 *s, const s32 *b) {
    s32 t0, t1, t2;
    if ((t0 = b[0], s[0] = t0, a[0] != t0) || (t1 = b[1], s[1] = t1, a[1] != t1) || (t2 = b[2], s[2] = t2, a[2] != t2)) {
        return 1;
    }
    return 0;
}

void func_02076f00(Obj *o) {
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
            func_02064f18(data_0213e434);
        }
    } else {
        func_0207ea00((u8 *) data_0213e434 + 0x21dc);
    }
    a = 1;
    if (m == 26 || m == 16 || m == 0 || m == 4) {
        a = 2;
    }
    if (m == 9 || m == 5 || m == 19 || m == 2 || m == 21) {
        *(s32 *) (f + 0x0)  = 0x46000;
        *(s32 *) (f + 0x1c) = 0x46000;
        data_02139fb4.f27c  = 0x46000;
    } else if (m == 0 || m == 1 || m == 4 || m == 6 || m == 10 || m == 14 || m == 22 || m == 23 || m == 25 || m == 27 ||
               m == 29 || m == 30 || m == 31 || m == 13) {
        *(s32 *) (f + 0x4)  = 0x2a000;
        *(s32 *) (f + 0x20) = 0x2a000;
        data_02139fb4.f27c  = 0x2a000;
    } else {
        *(s32 *) (f + 0x8)  = 0x32000;
        *(s32 *) (f + 0x24) = 0x32000;
        data_02139fb4.f27c  = 0x32000;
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
    func_020bc9f8(data_0213f98c, a, b);
    func_0203d0a4(0);
    *(volatile u16 *) 0x4000008 = (*(volatile u16 *) 0x4000008 & ~3) | 3;
    if (data_0213e434->flags & 0x100) {
        data_0213e434->flags &= ~0x100;
        func_020736bc((u8 *) data_0213e434 + 0x41f8);
        func_0205f278((u8 *) data_0213e434 + 0x4530);
        func_02074344((u8 *) data_0213e434 + 0x45e4);
    }
    func_02088048(data_0213e580, m);
    q = data_0213e580->q;
    if (o->f8 == 6) {
        s32 *v = data_0213e434->v44;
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
        func_020873e4(data_0213e580, q);
    } else {
        func_020845bc(data_0213e580->ffc, q, o->f10);
        func_020873e4(data_0213e580, q);
    }
    st = o->f8;
    if (st == 14) {
        func_0201d124(f + 0x64);
        func_020269b4(f + 0xc8);
        if (o->fc != 14) {
            *(u16 *) (f + 0x94) = 0x6d;
            func_020117e8(q, 3, f + 0x64, 0);
            *(u16 *) (f + 0xe4) = 0x1e;
            *(u16 *) (f + 0xf8) = 0x6c;
            func_020117e8(q, 8, f + 0xc8, 0);
        }
        func_02074b58((u8 *) data_0213e434 + 0x2164);
        func_02018acc(f + 0xc8);
        func_02018acc(f + 0x64);
    } else if (st == 15) {
        func_020834b0(data_0213e434->f18, q);
    }
    if (o->fc == 10) {
        func_020379ac(f + 0xa0);
        *(u8 *) (f + 0xb8)  = 1;
        *(s32 *) (f + 0xb0) = 6;
        func_020117e8(q, 0x33, f + 0xa0, 0);
        func_02018acc(f + 0xa0);
    }
    func_0207697c(o, &q->actor, m);
    func_0209b6fc(data_0213e580);
    func_02052ea0(func_0208488c(data_0213e580->ffc));
    func_02053d14(data_0213e580->f6c);
    func_02052d34(func_0208488c(data_0213e580->ffc));
    g = data_0213e434;
    if (g->f2f78 != 0) {
        func_02080300((u8 *) g + 0x21dc, o->fc);
    }
    func_0205ee88((u8 *) data_0213e434 + 0x4530, data_0213e580->ff4);
    func_020637bc((u8 *) data_0213e434 + 0x4620, data_0213e580->ff4);
    func_02073fdc((u8 *) data_0213e434 + 0x45e4, data_0213e580->ff4);
    func_0208387c(data_0213e434->f18, data_0213e580->ff4);
    o->f4d = 1;
    o->f44 = -1;
    o->f48 = -1;
    o->f4e = 0x2a0;
    o->f50 = 0x2a0;
    func_02076230(o, 1);
    o->f4c = 1;
    func_02072310(&o->sub);
    t                   = data_0213e434->sb;
    *(s32 *) (f + 0x18) = t;
    *(s32 *) (f + 0x28) = t;
    *(s32 *) (f + 0x14) = func_020f5eb8(data_0213e434->sa, t);
    func_02072d00(&o->sub, *(Fx32 *) (f + 0x14), 0);
    o->sub.f0();
    if ((u32) (o->f8 - 16) <= 1) {
        func_02075dec(o);
    }
    if (data_0213e434->flags & 0x80000) {
        func_020d59bc(0x4e);
        data_0213e434->flags &= ~0x80000;
    }
}
}
