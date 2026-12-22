/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
    u8 pad58[8];
    Fx32 vx;
    Fx32 vy;
    u8 pad68[4];
    Fx32 vz;

    s32 IsSet(u32 m) const {
        return (flags & m) ? 1 : 0;
    }
};

struct O {
    u8 pad[0x2ec];
    s16 f2ec;
    u8 f2ee;
    u8 pad2ef[0x304 - 0x2ef];
    u8 f304;
    u8 pad305[0x34c - 0x305];
    Spr *spr;
    u8 pad350[0x3a8 - 0x350];
    Spr *f3a8;
};

extern "C" {
void *func_020468a0(s32, s32, s32);
Spr *func_020170bc(void *, s32);
void func_02049b14(Spr *, s32);
void func_02016700(Spr *, void *);
void func_0201689c(Spr *, s32);
void func_020165b4(Spr *, u8);
s32 func_020d54a8(s32);
extern s32 data_027e0000;
extern u8 data_0212f440[];
extern u8 data_02117230[];

void func_02005b6c(O *o) {
    void *p;
    Spr *s;

    if (o->spr == NULL) {
        return;
    }
    if (o->spr->IsSet(0x400000)) {
        o->spr->flags &= ~0x10;
    }
    if (o->spr->y < Fx32(0xbe000)) {
        return;
    }
    o->spr->vy = Fx32(0);
    o->spr->vz = Fx32(0);
    if (o->spr != NULL) {
        ((V *) o->spr)->f1();
    }
    p = func_020468a0(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170bc(p, 0);
    }
    o->spr = (Spr *) p;
    func_02049b14(o->spr, 1);
    func_02016700(o->spr, data_0212f440);
    o->spr->flags |= 0x10;
    func_0201689c(o->spr, 2);
    func_020d54a8(0x125);
    o->spr->x = Fx32(0xc8000);
    o->spr->y = Fx32(0xbe000);
    o->f2ee   = 4;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    if (o->f3a8 != NULL) {
        if (o->f3a8 != NULL) {
            ((V *) o->f3a8)->f1();
        }
    }
    p = func_020468a0(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170bc(p, 0);
    }
    o->f3a8 = (Spr *) p;
    if (o->f304 != 0) {
        func_02049b14(o->f3a8, 5);
    }
    if (o->f2ec < 8) {
        func_02016700(o->f3a8, data_02117230 + o->f2ec * 8);
    } else {
        func_02016700(o->f3a8, data_02117230 + (o->f2ec - 9) * 8);
    }
    func_0201689c(o->f3a8, 3);
    o->f3a8->x  = Fx32(0xc8000);
    o->f3a8->y  = -Fx32(0x28000);
    o->f3a8->vy = Fx32(0x6000);
    func_020165b4(o->f3a8, 10);
    s = (Spr *) func_020468a0(0x74, 0, 4);
    if (s != NULL) {
        s = func_020170bc(s, 0);
    }
    func_02049b14(s, 5);
    if (o->f2ec < 8) {
        func_02016700(s, data_02117230 + o->f2ec * 8);
    } else {
        func_02016700(s, data_02117230 + (o->f2ec - 1) * 8);
    }
    if (s != NULL) {
        ((V *) s)->f1();
    }
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    o->f2ec = -1;
}
}
