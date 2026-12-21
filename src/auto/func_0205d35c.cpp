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

struct VB {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
};

struct Thing {
    u8 pad[4];
    u32 f4;
    u8 pad8[0xe0 - 8];
    VB vb;
};

struct Mdl {
    u8 pad[0x1c];
    Thing *f1c;
};

struct G {
    u8 pad[0xf8];
    Mdl *f8;
};

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Obj {
    u8 pad[0x24];
    u8 f24;
    u8 f25;
    u8 f26;
    u8 f27;
    u8 pad28[0x4c - 0x28];
    s32 f4c;
    u8 f50;
    u8 pad51;
    u16 f52;
    u16 f54;
    u8 pad56;
    s8 f57;
    Spr *s58;
    Spr *s5c;
    Spr *s60;
    Spr *s64;
    Spr *s68;
    Spr *s6c;
    Spr *s70;
    s8 f74;
    u8 pad75[3];
    Spr *s78;
    Spr *s7c;
    Spr *s80;
    Spr *s84;
    u8 f88;
    u8 f89;
    u8 f8a;
    u8 f8b;
    u8 f8c;
    u8 f8d;
    u8 f8e;
    u8 f8f;
    u8 f90;
    char names[40][50];
    u8 f861;
};

typedef struct {
    u8 b[0x34];
} Slot34;

extern "C" {
extern s32 data_027e0000;
extern Slot34 data_027e0014[];
extern u8 *data_0213e434;
extern G *data_0213e580;
extern C16 data_02131e7c;
extern C16 data_02131e84;
extern C16 data_02131e80;
extern C16 data_02131e78;
extern u8 data_02131ea0[];
extern u8 data_02131e90[];
extern u8 data_02131e98[];
extern u8 data_02131ec8[];
extern u8 data_02131e88[];
extern u8 data_02131ea8[];
extern u8 data_02131eb0[];
extern u8 data_02131eb8[];
extern u8 data_02131ec0[];
extern u8 data_02131ed0[];
extern u8 data_02131ed8[];
extern char data_02131f24[];
extern u16 data_0211e998;
extern u16 data_0211e994;

s32 func_020d59bc(s32);
void func_020105d0(Slot34 *);
void func_02011090(Mdl *, s32, s32, s32, s32);
void func_0200fb30(Mdl *, s32, s32);
void *func_0204688c(s32, s32, s32);
Thing *func_02014c30(void *, s32);
void func_0203c540(void);
void func_0203cfb0(s32);
void func_0203cec4(s32);
void func_0203d208(s32, C16);
void func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_02051b80(C16);
void func_0203cc08(s32, s32);
void func_0205077c(s32, s32, s32, s32, s32);
void func_0204ef3c(s32, s32);
void func_0204eef0(s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049b00(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
void func_02016688(Spr *, u16, s32);
void func_02046384(void *, s32, s32);
int func_0210823c(char *, const char *, ...);

static inline void Show(s32 bg, s32 id, s32 sc) {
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
    func_0203e23c(bg, id, 1, 0, 0, sc, p, q, 0);
}

static inline void ShowZ(s32 bg, s32 id, s32 sc) {
    Show(bg, id, sc);
}

static inline void Toggle(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

void func_0205d35c(Obj *o) {
    struct {
        C16 a;
        C16 b;
        C16 c;
        C16 d;
    } f;
    Thing *t;
    Spr *s;
    u16 anim;
    u8 i;

    o->f25                = 1;
    o->f4c                = func_020d59bc(0xe7);
    data_0213e434[0x3034] = 1;
    data_0213e434[0x3030] = 0;
    func_020105d0(&data_027e0014[data_027e0000]);
    Toggle();
    func_02011090(data_0213e580->f8, 0xc5, 0, 1, 0);
    func_0200fb30(data_0213e580->f8, 1, 0);
    t = (Thing *) func_0204688c(0x214, 3, 4);
    if (t != 0) {
        t = func_02014c30(t, 0xfd);
    }
    data_0213e580->f8->f1c = t;
    data_0213e580->f8->f1c->f4 &= ~4;
    data_0213e580->f8->f1c->vb.f7();
    Toggle();
    f.a = data_02131e7c;
    f.b = data_02131e84;
    f.c = data_02131e80;
    f.d = data_02131e78;
    func_0203c540();
    func_0203cfb0(0);
    func_0203cec4(0x1000);
    func_0203d208(2, f.d);
    ShowZ(2, 0x971, 0x100);
    func_0203d208(3, f.c);
    ShowZ(3, 0x970, 0x10);
    func_0203d208(0, f.a);
    ShowZ(0, 0x976, 0x100);
    func_0203d208(1, f.b);
    func_02051b80(*(C16 *) &f.b);
    func_0203cc08(1, 0);
    func_0205077c(0, 4, 6, 0x2e, 0);
    if (o->f24 != 0) {
        o->f88 = 1;
    } else {
        o->f88 = 0;
    }
    o->f50 = 0;
    func_0204ef3c(1, 0x1e);
    o->f52 = 0;
    o->f54 = 0;
    func_0204eef0((u16) (0x10 - o->f52), o->f52);

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s78 = s;
    func_02049b00(o->s78, 4);
    func_02016708(o->s78, data_02131ea0);
    o->s78->f4 |= 0x10;
    func_020168a4(o->s78, 1);
    o->s78->x = Fx32(0x20000);
    o->s78->y = Fx32(0x3a000);
    anim      = data_0211e998;
    func_02016688(o->s78, anim, 0);
    o->s78->f4 &= ~1;

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s7c = s;
    func_02049b00(o->s7c, 4);
    func_02016708(o->s7c, data_02131e90);
    o->s7c->f4 |= 0x10;
    func_020168a4(o->s7c, 1);
    o->s7c->x = Fx32(0x20000);
    o->s7c->y = Fx32(0x60000);
    func_02016688(o->s7c, anim, 0);
    o->s7c->f4 &= ~1;

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s80 = s;
    func_02049b00(o->s80, 5);
    func_02016708(o->s80, data_02131e98);
    func_020168a4(o->s80, 0);
    o->s80->x = Fx32(0xed000);
    o->s80->y = Fx32(0x11000);

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s84 = s;
    func_02049b00(o->s84, 6);
    func_02016708(o->s84, data_02131ec8);
    func_020168a4(o->s84, 0);
    o->s84->x = Fx32(0xed000);
    o->s84->y = Fx32(0x11000);
    o->s84->f4 &= ~1;

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s58 = s;
    func_02049b00(o->s58, 1);
    func_02016708(o->s58, data_02131e88);
    o->s58->f4 |= 0x10;
    func_020168a4(o->s58, 1);
    o->s58->x = Fx32(0x2e000);
    o->s58->y = Fx32(0x19000);
    func_02016688(o->s58, data_0211e994, 0);

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s5c = s;
    func_02049b00(o->s5c, 2);
    func_02016708(o->s5c, data_02131ea8);
    o->s5c->f4 |= 1;
    func_020168a4(o->s5c, 1);
    o->s5c->x = Fx32(0x8000);
    o->s5c->y = Fx32(0x88000);

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s60 = s;
    func_02049b00(o->s60, 3);
    func_02016708(o->s60, data_02131eb0);
    o->s60->f4 &= ~1;
    func_020168a4(o->s60, 1);
    o->s60->x = Fx32(0x8000);
    o->s60->y = Fx32(0x88000);

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s64 = s;
    func_02049b00(o->s64, 2);
    func_02016708(o->s64, data_02131eb8);
    o->s64->f4 |= 1;
    func_020168a4(o->s64, 1);
    o->s64->x = Fx32(0x58000);
    o->s64->y = Fx32(0x90000);

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s68 = s;
    func_02049b00(o->s68, 3);
    func_02016708(o->s68, data_02131ec0);
    o->s68->f4 &= ~1;
    func_020168a4(o->s68, 1);
    o->s68->x = Fx32(0x58000);
    o->s68->y = Fx32(0x90000);

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s6c = s;
    func_02049b00(o->s6c, 2);
    func_02016708(o->s6c, data_02131ed0);
    o->s6c->f4 |= 1;
    func_020168a4(o->s6c, 1);
    o->s6c->x = Fx32(0xa8000);
    o->s6c->y = Fx32(0x88000);

    s = (Spr *) func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    o->s70 = s;
    func_02049b00(o->s70, 3);
    func_02016708(o->s70, data_02131ed8);
    o->s70->f4 &= ~1;
    func_020168a4(o->s70, 1);
    o->s70->x = Fx32(0xa8000);
    o->s70->y = Fx32(0x88000);

    o->f74  = -1;
    o->f89  = 0;
    o->f8a  = 0;
    o->f861 = 1;
    o->f8b  = 0x3c;
    o->f8c  = 0;
    o->f8d  = 0;
    o->f8e  = 0;
    o->f8f  = 0;
    o->f90  = 1;
    o->f57  = -1;
    for (i = 0; i < 40; i++) {
        func_02046384(o->names[i], 0, 0x32);
        func_0210823c(o->names[i], data_02131f24, i);
    }
    o->f26 = 0;
    o->f27 = 0;
}
}
