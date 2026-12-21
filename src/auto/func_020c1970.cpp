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
    Fx32 x, y;
    Vec2() {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    void Set(const Vec2 &b) {
        x = b.x;
        y = b.y;
    }
};

struct B4 {
    u8 a, b, c, d;
};

struct Item {
    u8 pad0[0xa];
    u16 idx;
    u8 pad1[0x14 - 0xc];
    u32 lo : 12;
    u32 pal : 4;
    u32 hi : 16;
    u8 pad2[0x50 - 0x18];
    Vec2 pos;
    u8 pad3[0x130 - 0x58];
    void *p130;
    u8 pad4[0x138 - 0x134];
    s32 f138;
    u8 pad5[0x14c - 0x13c];
    s32 f14c;
    s32 f150;
    u8 pad6[0x168 - 0x154];
    u8 f168;
    u8 sel;
};

struct Obj {
    u8 pad[0xcc];
    Item *a[6];
    Item *b[14];
};

extern "C" {
extern u8 *data_0213e434;
extern Vec2 data_0214012c[];
extern s32 data_027e0000;

void func_0203f05c(void *, s32, s32);
void func_02083d60(u8 *, s32);
void func_02073cd0(u8 *, B4, void *);
void func_02083dc8(u8 *, s32);
void func_02073c24(u8 *, s32);
}

static inline void *PalAddr(s32 slot) {
    return (u8 *) 0x5000200 + data_027e0000 * 0x400 + slot * 0x20;
}

extern "C" void func_020c1970(Obj *o, s32 b, s32 flag) {
    u8 *g;
    u8 *e;
    s32 i;
    s32 k;
    s32 j;
    s32 m;
    Item *t;
    Item *it;
    B4 s;

    g            = data_0213e434;
    e            = g + 0x41f8;
    i            = flag ? b : *(s32 *) (g + 0x215c);
    b            = flag ? *(s32 *) (e + *(s32 *) (e + 0x2e0) * 0x58 + 0x54) : b;
    t            = o->a[i];
    o->a[i]      = o->b[b];
    o->b[b]      = t;
    o->a[i]->sel = !o->a[i]->sel;
    o->b[b]->sel = !o->b[b]->sel;
    if (flag) {
        t = o->a[i];
        for (k = i; k < 5; k++) {
            s32 n        = k + 1;
            o->a[k]      = o->a[n];
            o->a[k]->idx = k;
            func_0203f05c(PalAddr(k + 2), n * 0x10, 0x10);
            o->a[k]->pal = k + 1;
            o->a[k]->pos = data_0214012c[k];
        }
        o->a[5]      = t;
        o->a[5]->idx = 5;
        o->b[b]->idx = b;
        o->b[b]->pal = 7;
        func_02083d60(g + 0x18, i);
        it  = o->b[b];
        s.b = it->f14c;
        s.c = it->f150;
        s.a = it->f138;
        s.d = it->f168;
        func_02073cd0(e, s, it->p130);
    } else {
        t = o->b[b];
        for (j = b; j < 13; j = m) {
            m            = j + 1;
            o->b[j]      = o->b[m];
            o->b[j]->idx = j;
        }
        o->b[13]      = t;
        o->b[13]->idx = 13;
        o->b[13]->pal = 7;
        o->a[i]->idx  = i;
        func_0203f05c(PalAddr(7), (i + 1) * 0x10, 0x10);
        o->a[i]->pal = i + 1;
        func_02083dc8(g + 0x18, o->a[i]->f138);
        func_02073c24(e, b);
    }
}
