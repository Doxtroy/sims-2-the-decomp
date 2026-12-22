/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;
typedef struct {
    u16 pri : 2;
    u16 cb : 3;
    u16 r5 : 3;
    u16 sb : 5;
    u16 r13 : 3;
} BgCnt;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x, y;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 v);
};

struct Spr {
    void *vt;
    u32 f4;
    u8 pad8[2];
    u16 fa;
    u8 padc[8];
    u32 f14;
    u8 pad18[0x50 - 0x18];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x90 - 0x58];
    void *f90;
    s32 f94;
    s32 f98;
    u8 f9c;
    u8 f9d;
};

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[0x300];
} Blk;

typedef struct {
    union {
        Blk b;
        u8 rows[0x20][0x30];
    };
    s32 f600;
    u8 f604, f605, f606;
} G;
typedef struct {
    G *p;
    u8 pad4[0x30];
    s32 f34;
    u8 f38;
    u8 f39;
} GG;

struct Obj {
    u8 pad0[0x30];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    u8 pad40[0x650 - 0x40];
    Blk b650;
    s32 fc50;
    u8 fc54, fc55, fc56;
    u8 padc57[0xc69 - 0xc57];
    u8 fc69;
    u8 padc6a[2];
    s32 fc6c;
    Spr *fc70[10];
    Spr *fc98;
    Spr *fc9c;
    Spr *fca0;
    Spr *fca4;
    Spr *fca8[15];
    u8 *fce4;
};

extern "C" {
extern C16 data_02124510;
extern C16 data_02124514;
extern C16 data_02124518;
extern C16 data_0212451c;
extern BgCnt data_0212450c;
extern u8 *data_02139a84;
extern GG data_0213e0c8;
extern u16 data_02124544[];
extern u8 data_0212faf8[];
extern u8 data_02124610[];
extern u8 data_02124600[];
extern u8 data_02124550[];
extern u8 data_02124560[];
extern Vec2 data_0213e104[];
extern Vec2 data_0213e174[];
extern u8 data_02134924[];
extern u8 data_02134890[];
extern u8 data_021348d8[];
extern u8 data_02124620[];
extern u8 data_02124628[];
extern u8 data_02124630[];

void func_0203cfe4(s32);
void func_0203cf44(s32);
void func_0203d23c(s32, C16);
void func_0203e270(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_02058d4c(u8 *);
u8 *func_020468a0(s32, s32, s32);
void func_0203f1ac(u16, s32, s32);
s32 func_020445ec(s32);
void func_02017760(Spr *, u16);
void func_02017378(Spr *, Fx32, Fx32, Fx32, Fx32);
void func_02017224(Spr *, Spr *);
void func_02016700(Spr *, void *);
void func_0209d208(Obj *, s32);
void func_020d54a8(s32);
void func_0203f220(void *, s32, s32);

static inline void Show(s32 bg, s32 id) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e270(bg, id, 0, 0, 0, 0x100, p, q, 0);
}

static inline void ShowZ(s32 bg, s32 id) {
    Show(bg, id);
}

void func_0209d964(Obj *o) {
    u8 *g;
    G *b;
    Spr *s;
    s32 i;

    func_0203cfe4(0);
    func_0203cf44(0x1000);
    func_0203d23c(3, data_02124510);
    ShowZ(3, 0x178f);
    func_0203d23c(2, data_02124514);
    ShowZ(2, 0x178e);
    func_0203d23c(1, data_02124518);
    ShowZ(1, 0x178d);
    func_0203d23c(1, data_0212451c);
    ShowZ(1, 0x178d);
    g                    = data_02139a84;
    *(s32 *) (g + 0xd90) = 0;
    *(s32 *) (g + 0xd94) = data_0212450c.cb;
    *(s32 *) (g + 0xd98) = data_0212450c.sb;
    *(s32 *) (g + 0xda0) = 0xf;
    *(s32 *) (g + 0xd9c) = 0;
    g[0xda4]             = 1;
    g[0xda5]             = 0;
    *(s32 *) (g + 8)     = 0;
    func_02058d4c(g);
    if (data_0213e0c8.p == 0) {
        b = (G *) func_020468a0(0x608, 3, 4);
        if (b != 0) {
            u32 r;
            u32 c;
            b->f605 = 0;
            for (r = 0; r < 0x20; r++) {
                for (c = 0; c < 0x30; c++) {
                    b->rows[r][c] = 1;
                }
            }
            b->f600 = 4;
        }
        data_0213e0c8.p = b;
    }
    for (i = 0; i < 5; i++) {
        func_0203f1ac(data_02124544[i], (i + 1) * 16, 16);
    }
    o->fce4 = (u8 *) func_020445ec(0x178c);

    s = (Spr *) func_020468a0(0xa0, 0, 4);
    if (s != 0) {
        func_02017760(s, 0xb);
        s->vt  = data_0212faf8;
        s->f90 = data_02124610;
        s->f94 = data_02124550[0xb];
        s->f98 = 0;
        s->f9c = 1;
        s->f9d = 0;
        ((VA *) s)->f9(s->f9d);
    }
    s->f14 = (s->f14 & ~0xc00) | 0x400;
    func_02017378(s, Fx32(0), Fx32(0), Fx32(0x18000), Fx32(0x18000));
    s->x    = data_0213e104[11].x;
    s->y    = data_0213e104[11].y;
    o->fc9c = s;

    s = (Spr *) func_020468a0(0xa0, 0, 4);
    if (s != 0) {
        func_02017760(s, 10);
        s->vt  = data_0212faf8;
        s->f90 = data_02124600;
        s->f94 = data_02124550[0xb];
        s->f98 = 0;
        s->f9c = 1;
        s->f9d = 0;
        ((VA *) s)->f9(s->f9d);
    }
    s->f14 = (s->f14 & ~0xc00) | 0x400;
    func_02017224(s, o->fc9c);
    s->x    = data_0213e104[10].x;
    s->y    = data_0213e104[10].y;
    o->fc98 = s;

    for (i = 0; i <= 9; i++) {
        s = (Spr *) func_020468a0(0x94, 0, 4);
        if (s != 0) {
            func_02017760(s, i);
            s->vt  = data_02134924;
            s->f90 = o;
        }
        s->f14 = (s->f14 & ~0xc00) | 0x400;
        s->x   = data_0213e104[i].x;
        s->y   = data_0213e104[i].y;
        func_02017224(s, o->fc9c);
        s->f14 = (s->f14 & ~0xf000) | ((data_02124550[s->fa] & 0xf) << 12);
        func_02016700(s, data_02124560 + s->fa * 16);
        o->fc70[i] = s;
    }

    s = (Spr *) func_020468a0(0x94, 0, 4);
    if (s != 0) {
        func_02017760(s, 0xc);
        s->vt  = data_02134890;
        s->f90 = o;
    }
    s->f14 = (s->f14 & ~0xf000) | ((data_02124550[0xc] & 0xf) << 12);
    s->f14 = (s->f14 & ~0xc00) | 0x400;
    func_02016700(s, data_02124620);
    s->x = data_0213e104[12].x;
    s->y = data_0213e104[12].y;
    func_02017224(s, o->fc9c);
    o->fca0 = s;

    s = (Spr *) func_020468a0(0x94, 0, 4);
    if (s != 0) {
        func_02017760(s, 0xd);
        s->vt  = data_02134890;
        s->f90 = o;
    }
    s->f14 = (s->f14 & ~0xf000) | ((data_02124550[0xd] & 0xf) << 12);
    s->f14 = (s->f14 & ~0xc00) | 0x400;
    func_02016700(s, data_02124628);
    s->x = data_0213e104[13].x;
    s->y = data_0213e104[13].y;
    func_02017224(s, o->fc9c);
    o->fca4 = s;

    for (i = 0; i < 15; i++) {
        s = (Spr *) func_020468a0(0x94, 0, 4);
        if (s != 0) {
            func_02017760(s, i);
            s->vt  = data_021348d8;
            s->f90 = o;
        }
        s->f14 = (s->f14 & ~0xc00) | 0xc00;
        s->f14 = (s->f14 & ~0xf000) | 0x5000;
        s->x   = data_0213e174[i].x;
        s->y   = data_0213e174[i].y;
        func_02017378(s, Fx32(0), Fx32(0), Fx32(0x18000), Fx32(0x14000));
        func_02016700(s, data_02124630);
        s->f4 &= ~1;
        o->fca8[i] = s;
    }

    o->f3c  = 0;
    o->f38  = 3;
    o->fc69 = 0;
    {
        G *gp   = data_0213e0c8.p;
        o->b650 = gp->b;
        o->fc50 = gp->f600;
        o->fc54 = gp->f604;
        o->fc55 = gp->f605;
        o->fc56 = gp->f606;
    }
    o->f30            = 0;
    o->fc6c           = -1;
    data_0213e0c8.f39 = 0;
    func_0209d208(o, o->f30);
    {
        s32 n = o->f38;
        o->fca8[n]->f4 &= ~1;
        o->fca8[n]->f4 |= 1;
        if (o->f38 != n) {
            func_020d54a8(0xbd);
        }
        o->f38 = n;
    }
    data_0213e0c8.p->f600 = o->f38 + 1;
    func_0203f220(o->fce4 + o->f3c * 32, 16, 16);
}
}
