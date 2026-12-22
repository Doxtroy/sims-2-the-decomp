/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W32;

typedef struct {
    s32 x, y;
} Pos;

typedef struct {
    u8 pad0[0x14];
    u32 x14;
    u16 x18;
    u16 pad1a;
    u8 pad1c[0x2c - 0x1c];
} Ent;

typedef struct {
    u8 pad0[0x21dc];
    Ent ents[24];
} Game;

typedef struct {
    u8 pad0[0xc];
    u8 *xc;
    u8 pad10[0x18 - 0x10];
    s32 x18;
    s32 n;
    s32 x20;
    s32 x24;
    u8 pad28[4];
    Ent *list[24];
    u8 *spr[4];
    u8 *x9c;
    u8 *xa0;
    u8 *xa4;
    u8 *xa8;
    u8 *xac;
    s32 xb0;
} Obj;

struct VObj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8);
};

extern "C" {
extern Game *data_0213e2f4;
extern u8 data_02132490[];
extern Pos data_0213e3e0[];
extern u8 data_02132464[];
extern Pos data_0213e3d0[];
extern u8 data_0211f818[];
extern u8 data_0211f820[];
extern u8 data_0211f828[];
extern u8 data_0212feb8[];
extern u8 data_0211f830[];
extern s32 data_027e0000;
extern u8 data_021323f0[];

void func_020519d8(s32, s32, s32);
s32 func_020521e0(s32);
s32 func_020512c0(s32, s32, s32, s32, s32);
u8 *func_02046814(s32, s32, s32);
void func_02017768(u8 *, u16);
void func_02017380(u8 *, W32, W32, W32, W32);
void *func_0208af70(u16);
void func_02016708(u8 *, void *);
u8 *func_020170c4(u8 *, s32);
s32 func_02044560(s32);
u8 *func_020467f4(s32);
u8 *func_0203f840(u8 *, void *, s32, void *, W32);
void func_0206fd18(Obj *);

void func_02070270(Obj *o) {
    u8 F[0x68];
    s32 i;
    Ent *ent;
    s32 j;
    u8 *e;
    s32 m;
    s32 k;
    u8 *s;
    s32 *d;
    s32 t;
    Pos *tbl;
    u8 *q;

    func_020519d8(3, 0, 0);
    o->x18 = func_020512c0(1, 0x90, 0xb, func_020521e0(0x72e), 1);
    o->x18 = func_020512c0(o->x18, 0xcc, 0x35, func_020521e0(0xb5), 1);
    o->x18 = func_020512c0(o->x18, 0xcc, 0x5c, func_020521e0(0xb6), 1);
    o->n   = 0;
    for (i = 0; i < 24; i++) {
        ent = &data_0213e2f4->ents[i];
        if (ent->x14 & 1) {
            o->list[o->n++] = ent;
        }
    }
    o->x20 = 0;
    for (j = 0; j < 4; j++) {
        e = func_02046814(0x94, 0, 4);
        if (e != NULL) {
            func_02017768(e, (u16) j);
            *(u8 **) e           = data_02132490;
            *(Obj **) (e + 0x90) = o;
            *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xf000) | ((((u16) j + 8) & 0xf) << 12);
            *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xc00) | 0x800;
            *(s32 *) (F + 0x28)  = 0x10000;
            *(s32 *) (F + 0x24)  = 0x10000;
            *(s32 *) (F + 0x20)  = -0x10000;
            *(s32 *) (F + 0x1c)  = -0x10000;
            func_02017380(e, *(W32 *) (F + 0x1c), *(W32 *) (F + 0x20), *(W32 *) (F + 0x24), *(W32 *) (F + 0x28));
        }
        o->spr[j] = e;
        if (j < o->n) {
            func_02016708(o->spr[j & 3], func_0208af70(o->list[j]->x18));
        } else {
            *(u32 *) (o->spr[j] + 4) &= ~1;
        }
    }
    o->x24 = -(o->n == 0);
    tbl    = data_0213e3e0;
    for (m = 0; m < 4; m++) {
        k                   = (m - o->x20) & 3;
        s                   = o->spr[m];
        d                   = (s32 *) (s + 0x50);
        t                   = tbl[k].x;
        *(s32 *) (F + 0x50) = t;
        d[0]                = t;
        t                   = tbl[k].y;
        *(s32 *) (F + 0x54) = t;
        d[1]                = t;
    }

    e = func_02046814(0x98, 0, 4);
    if (e != NULL) {
        func_02017768(e, 0);
        *(u8 **) e           = data_02132464;
        *(Obj **) (e + 0x90) = o;
        *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xf000) | 0x5000;
        *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xc00) | 0x800;
        t                    = data_0213e3d0[0].x;
        *(s32 *) (F + 0x58)  = t;
        *(s32 *) (e + 0x50)  = t;
        t                    = data_0213e3d0[0].y;
        *(s32 *) (F + 0x5c)  = t;
        *(s32 *) (e + 0x54)  = t;
        func_02016708(e, data_0211f818);
        *(s32 *) (F + 0x38) = 0x8000;
        *(s32 *) (F + 0x34) = 0x10000;
        *(s32 *) (F + 0x30) = -0x8000;
        *(s32 *) (F + 0x2c) = -0x10000;
        func_02017380(e, *(W32 *) (F + 0x2c), *(W32 *) (F + 0x30), *(W32 *) (F + 0x34), *(W32 *) (F + 0x38));
    }
    o->x9c = e;
    e      = func_02046814(0x98, 0, 4);
    if (e != NULL) {
        func_02017768(e, 1);
        *(u8 **) e           = data_02132464;
        *(Obj **) (e + 0x90) = o;
        *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xf000) | 0x5000;
        *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xc00) | 0x800;
        t                    = data_0213e3d0[1].x;
        *(s32 *) (F + 0x60)  = t;
        *(s32 *) (e + 0x50)  = t;
        t                    = data_0213e3d0[1].y;
        *(s32 *) (F + 0x64)  = t;
        *(s32 *) (e + 0x54)  = t;
        func_02016708(e, data_0211f820);
        *(s32 *) (F + 0x48) = 0x8000;
        *(s32 *) (F + 0x44) = 0x10000;
        *(s32 *) (F + 0x40) = -0x8000;
        *(s32 *) (F + 0x3c) = -0x10000;
        func_02017380(e, *(W32 *) (F + 0x3c), *(W32 *) (F + 0x40), *(W32 *) (F + 0x44), *(W32 *) (F + 0x48));
    }
    o->xa0 = e;
    *(u32 *) (o->x9c + 4) &= ~1;
    *(u32 *) (o->xa0 + 4) &= ~1;

    e = func_02046814(0x74, 0, 4);
    if (e != NULL) {
        e = func_020170c4(e, 0);
    }
    o->xa4                   = e;
    *(u32 *) (o->xa4 + 0x14) = (*(u32 *) (o->xa4 + 0x14) & ~0xf000) | 0x6000;
    *(u32 *) (o->xa4 + 0x14) = (*(u32 *) (o->xa4 + 0x14) & ~0xc00) | 0x400;
    func_02016708(o->xa4, data_0211f828);
    *(u32 *) (o->xa4 + 4) &= ~1;

    e = func_02046814(0xa0, 0, 4);
    if (e != NULL) {
        func_02017768(e, 0);
        *(u8 **) e          = data_0212feb8;
        *(u8 **) (e + 0x90) = data_0211f830;
        *(s32 *) (e + 0x94) = 1;
        *(s32 *) (e + 0x98) = 0;
        e[0x9c]             = 1;
        e[0x9d]             = 0;
        ((VObj *) e)->f9(e[0x9d]);
    }
    o->xa8             = e;
    *(s32 *) (F + 0xc) = 0x13000;
    *(s32 *) (F + 0x8) = 0x34000;
    *(s32 *) (F + 0x4) = 0;
    *(s32 *) (F + 0x0) = 0;
    func_02017380(o->xa8, *(W32 *) (F + 0x0), *(W32 *) (F + 0x4), *(W32 *) (F + 0x8), *(W32 *) (F + 0xc));
    *(s32 *) (F + 0x10) = 0x9f000;
    *(s32 *) (F + 0x14) = 0x1b000;
    d                   = (s32 *) (o->xa8 + 0x50);
    d[0]                = *(s32 *) (F + 0x10);
    t                   = *(s32 *) (F + 0x14);
    *(s32 *) (F + 0x4c) = t;
    d[1]                = t;
    *(u32 *) (o->xa8 + 4) &= ~1;
    *(u32 *) (o->xa8 + 0x14) = (*(u32 *) (o->xa8 + 0x14) & ~0xc00) | 0x400;
    q                        = o->xc;
    *(s32 *) (q + 0xd4)      = 0x50;
    *(s32 *) (q + 0xd8)      = 0x20;
    *(s32 *) (q + 0xdc)      = 0x53;
    *(s32 *) (q + 0xe0)      = 0x23;
    o->xb0                   = func_02044560(0x1c1b);
    e                        = func_020467f4(0x18);
    if (e != NULL) {
        *(s32 *) (F + 0x18) = 0x100;
        e = func_0203f840(e, (u16 *) ((data_027e0000 << 10) + 0x5000200) + 0x70, o->xb0, data_021323f0, *(W32 *) (F + 0x18));
    }
    o->xac = e;
    func_0206fd18(o);
}
}
