/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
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
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
};

struct Ent16 {
    char name[15];
    u8 flag;
};
struct Ent64 {
    char name[15];
    u8 flag;
    u8 rest[0x30];
};
struct Big {
    u8 pad[0x46b4];
    Ent16 a[3];
    Ent64 b[3];
};

struct Sub104 {
    u8 pad[0x88];
    s32 f88;
};

struct Obj {
    u8 pad0[8];
    s32 f8;
    u8 pad0c[0x2c - 0xc];
    u8 f2c[0x10c - 0x2c];
    Spr **f10c;
    Spr **f110;
    Sub104 *f114;
    char names[3][16];
    void *f148;
};

struct PalTab {
    U16Pair p;
    u16 pal[3];
};

extern "C" {
extern Big *data_0213df5c;
extern C16 data_02125554;
extern C16 data_02125558;
extern u8 *data_02139a84;
extern U16Pair data_0212555c;
extern PalTab data_02125560;
extern u8 data_0212556c[][2];
extern u8 data_02125574[][2];
extern u8 data_0212558c[];
extern u8 data_021255a4[][2][8];
extern u8 data_021255d4[][16];
extern u8 data_0212faf8[];

u8 *func_020462e0(void *, void *, u32);
void *func_02046894(s32, s32, s32);
void func_020ac9e0(Obj *, void *, s32, s32);
void func_0203cfe4(s32);
void func_0203cef8(s32);
void func_0203d23c(s32, C16);
void func_0203cc3c(s32, s32);
void func_0203e270(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_02051dbc(C16);
void func_02051b54(s32, s32, s32);
u8 *func_020524a8(s32);
s32 func_0205134c(s32, s32, s32, void *, s32);
void func_02058d4c(u8 *);
void func_02050718(s32, s32, s32, s32, s32);
void func_02049c1c(s32, u16 *);
u8 *func_020468a0(s32, s32, s32);
void func_02017760(u8 *, u16);
void func_0201689c(Spr *, s32);
void func_02017378(Spr *, Fx32, Fx32, Fx32, Fx32);
u8 *func_020170bc(u8 *, s32);
void func_02016700(Spr *, void *);
void func_02049b14(Spr *, s32);
void func_02089954(void *, void *, s32, U16Pair, U16Pair, C16, s32, s32, s32);

static inline void Show(s32 bg, s32 id, s32 fl) {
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
    func_0203e270(bg, id, 1, 0, 0, 0x100, p, q, fl);
}

static inline void ShowZ(s32 bg, s32 id, s32 fl) {
    Show(bg, id, fl);
}

void func_020ad078(Obj *o) {
    s32 i;
    u8 *e;
    u8 *g;
    C16 c;
    C16 c2;
    u16 *pp;
    u8 *ap;

    switch (o->f8) {
        case 0: {
            s32 offa;
            char *dsta;
            dsta = o->names[0];
            i    = 0;
            offa = 0;
            for (; i < 3; i++) {
                if (data_0213df5c->a[i].flag != 0) {
                    func_020462e0(dsta, (u8 *) data_0213df5c->a + offa, 16);
                } else {
                    o->names[i][0] = 0;
                }
                offa += 16;
                dsta += 16;
            }
        }
            o->f148 = func_02046894(0x3fe4, 3, 4);
            func_020ac9e0(o, o->f148, o->f114->f88, 0x7fc0);
            break;
        case 1: {
            s32 offb;
            char *dstb;
            dstb = o->names[0];
            i    = 0;
            offb = 0;
            for (; i < 3; i++) {
                if (data_0213df5c->b[i].flag != 0) {
                    func_020462e0(dstb, (u8 *) data_0213df5c->b + offb, 16);
                } else {
                    o->names[i][0] = 0;
                }
                offb += 0x40;
                dstb += 16;
            }
        }
            o->f148 = 0;
            break;
    }
    func_0203cfe4(0);
    func_0203cef8(0x1000);
    func_0203d23c(3, data_02125554);
    ShowZ(3, 0x13ed, 0);
    c  = data_02125558;
    c2 = c;
    func_0203d23c(0, c2);
    func_0203cc3c(0, 0);
    func_02051dbc(c2);
    func_02051b54(0, 3, 0);
    func_0205134c(0x61, 0x2d, 0x1c, func_020524a8(0x70c), 1);
    func_02051b54(3, 0, 0);
    func_0205134c(0x81, 0x6d, 7, func_020524a8(0x70d), 1);
    g                    = data_02139a84;
    *(s32 *) (g + 0xd90) = 1;
    *(s32 *) (g + 0xd94) = 4;
    *(s32 *) (g + 0xd98) = 0x1d;
    *(s32 *) (g + 0xda0) = 0xf;
    *(s32 *) (g + 0xd9c) = 0;
    g[0xda4]             = 1;
    g[0xda5]             = 0;
    *(s32 *) (g + 8)     = 0;
    func_02058d4c(g);
    for (i = 0; i < 3; i++) {
        func_02051dbc(c);
        func_02051b54(3, 0, 0);
        func_0205134c(i * 32 + 1, 0xbd, i * 0x33 + 0x4b, o->names[i], 0);
    }
    func_02050718(0x20, 1, 0x2e, 0x2e, 0);
    func_02050718(0x20, 0x2e, 0x2e, 0x2e, 1);
    pp = &data_02125560.pal[1];
    for (i = 1; i < 3; i++) {
        func_02049c1c(i, pp);
        pp++;
    }
    o->f10c = (Spr **) func_02046894(0x10, 3, 4);
    ap      = data_021255d4[0];
    for (i = 0; i < 4; i++) {
        e = func_020468a0(0xa0, 3, 4);
        if (e != NULL) {
            func_02017760(e, 0);
            *(u8 **) e          = data_0212faf8;
            *(u8 **) (e + 0x90) = ap;
            *(s32 *) (e + 0x94) = 1;
            *(s32 *) (e + 0x98) = 0;
            e[0x9c]             = 1;
            e[0x9d]             = 0;
            ((VA *) e)->f9(e[0x9d]);
        }
        o->f10c[i]    = (Spr *) e;
        o->f10c[i]->x = Fx32(data_02125574[i][0] << 12);
        o->f10c[i]->y = Fx32(data_02125574[i][1] << 12);
        func_0201689c(o->f10c[i], 1);
        func_02017378(o->f10c[i], Fx32(-0x4000), Fx32(-0x4000), Fx32(0x20000), Fx32(0x20000));
        ap += 16;
    }
    {
        u8 *aq;
        o->f110 = (Spr **) func_02046894(0xc, 3, 4);
        aq      = data_021255a4[0][0];
        for (i = 0; i < 3; i++) {
            e = func_020468a0(0x74, 3, 4);
            if (e != NULL) {
                e = func_020170bc(e, 0);
            }
            o->f110[i]    = (Spr *) e;
            o->f110[i]->x = Fx32(data_0212556c[i][0] << 12);
            o->f110[i]->y = Fx32(data_0212556c[i][1] << 12);
            func_0201689c(o->f110[i], 1);
            func_02016700(o->f110[i], aq + (i == 0 ? 1 : 0) * 8);
            func_02049b14(o->f110[i], i == 0 ? 2 : 1);
            aq += 16;
        }
    }
    func_02089954(o->f2c, data_0212558c, 5, data_02125560.p, data_0212555c, c, 0xd1, 3, 1);
}
}
