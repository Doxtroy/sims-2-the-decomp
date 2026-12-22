/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    Fx32 x;
    Fx32 y;
};

struct Tile {
    u16 id;
};

struct Spr {
    virtual void f0();
    virtual void f1();
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void f2(Tile *t);
    virtual void f3(Tile *t);
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    u8 pad4[0x30];
};

struct Item {
    Tile *type;
    Spr *obj;
    Vec2 pos;
    u8 sel;
    u8 pad11[3];
};

struct O {
    u8 pad0[0x24];
    List deck;
    List hand0;
    List hand1;
    Item own[10];
    Item other[10];
    u8 pad250[0x74];
    u8 f2c4[5];
    u8 pad2c9[3];
    s32 score[2];
    u8 pad2d4[8];
    s32 f2dc;
    s32 f2e0;
    s32 f2e4;
    s32 f2e8;
    u8 pad2ec[3];
    s8 f2ef;
    u8 f2f0;
    u8 f2f1;
    u8 f2f2;
    u8 pad2f3;
    u8 f2f4;
    u8 pad2f5[6];
    u8 f2fb;
    u8 f2fc[8];
    u8 pad304;
    u8 f305;
    u8 pad306[0x5a];
    Spr *s360;
    u8 pad364[0x40];
    Spr *f3a4;
    Spr *f3a8;
    u8 pad3ac[0x2e];
    s16 f3da;
    s16 f3dc;
    s16 f3de;
    Vec2 f3e0;
};

extern "C" {
void func_020081f0(O *, Item *, s32, s32, u8);
u16 func_0204560c(List *);
Tile **func_0204561c(List *);
void func_0200962c(O *);
u16 func_020cc024(void);
void func_020cbfc4(u16);
void func_0204cc68(u32);
void func_02009240(O *);
void func_0200a380(O *);
char *func_02052258(s32);
void func_02018554(Spr *, char *);
void func_02018520(Spr *, s32, s32);
extern s32 data_027e0000;
extern s32 data_021176f4[];

static inline void Release(Spr *p) {
    if (p != NULL) {
        p->f1();
    }
}

void func_02008e9c(O *o) {
    u8 i;
    Tile *t;

    o->f3da   = 0;
    o->f3dc   = 0;
    o->f3de   = -1;
    o->f3e0.x = Fx32(0);
    o->f3e0.y = Fx32(0);
    if (o->f2ef < 2 && o->f2ef >= 0) {
        o->score[o->f2ef] += o->f2e4;
        o->f2e4 = 0;
    }
    for (i = 0; i < 10; i++) {
        if (o->own[i].type != NULL) {
            func_020081f0(o, o->own, i, 1, 0);
        }
        if (o->other[i].type != NULL) {
            func_020081f0(o, o->other, i, 1, 0);
        }
    }
    for (i = 0; i < 5; i++) {
        o->f2c4[i] = 0;
    }
    if (o->f3a4 != NULL) {
        Release(o->f3a4);
        o->f3a4 = 0;
    }
    while (func_0204560c(&o->hand0) != 0) {
        t = *func_0204561c(&o->hand0);
        o->deck.f2(t);
        o->hand0.f3(t);
    }
    o->hand0.f7();
    while (func_0204560c(&o->hand1) != 0) {
        t = *func_0204561c(&o->hand1);
        o->deck.f2(t);
        o->hand1.f3(t);
    }
    o->hand1.f7();
    func_0200962c(o);
    if (o->f2f4 != 0) {
        func_020cbfc4(func_020cc024() + 1);
        func_0204cc68(func_020cc024());
        func_02009240(o);
    } else {
        func_02009240(o);
    }
    func_0200a380(o);
    for (i = 0; i < 8; i++) {
        o->f2fc[i] = 0;
    }
    if (o->f2ef == 0) {
        o->f2f1 = 1;
    } else {
        o->f2f1 = 0;
    }
    o->f2f0 = 7;
    o->f2ef = 2;
    o->f2fb = 0;
    o->f2e0 = -1;
    o->f2dc = -1;
    o->f305 = 0;
    o->f2e8 = 10;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    if ((o->f2f1 == 1 && o->f2f4 == 1) || (o->f2f1 == 0 && o->f2f4 == 2)) {
        func_02018554(o->s360, func_02052258(data_021176f4[9]));
    } else {
        func_02018554(o->s360, func_02052258(data_021176f4[o->f2f0]));
    }
    func_02018520(o->s360, 0x80, 0x16);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    if (o->f3a8 != NULL) {
        Release(o->f3a8);
        o->f3a8 = 0;
    }
}
}
