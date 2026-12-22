/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void func_02050b1c(s32 a, s32 b, s32 c);
void func_02051b54(s32 a, s32 b, s32 c);
void *func_020524a8(s32 a);
s32 func_0205134c(s32 a, s32 b, s32 c, void *d, s32 e);
s32 func_0205161c(s32 a, s32 b, s32 c, s32 d, void *e, s32 f);
void func_0203f1ac(s32 a, s32 b, s32 c);
}

struct Fx32 {
    s32 v;
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Spr {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x48];
    Vec2 pos;
};

struct Info {
    u8 pad0[4];
    s32 name;
    u16 desc;
};

struct Obj {
    u8 pad0[0x18];
    Spr *icons[6];
    Spr *f30;
    Spr *f34;
    u8 pad38[8];
    Info *f40[6];
    Info *f58[6];
    u8 pad70[4];
    s32 sel;
    s32 text;
};

extern "C" void func_0206d6f4(Obj *o, s32 idx) {
    u16 desc;

    func_02050b1c(4, 1, 0x1B);
    func_02050b1c(4, 2, 0x1B);
    func_02050b1c(4, 4, 0x1B);
    func_02050b1c(4, 5, 0x1B);
    func_02050b1c(4, 6, 0x1F);
    func_02050b1c(4, 7, 0x1F);
    func_02050b1c(4, 8, 0x1F);
    desc = o->f58[idx]->desc;
    func_02051b54(3, 0, 0);
    if (desc == 0) {
        o->text = func_0205134c(1, 0x80, 0xB, func_020524a8(0x72C), 1);
    } else {
        o->text = func_0205134c(1, 0x80, 0xB, func_020524a8(0x72C), 1);
        o->text = func_0205134c(o->text, 0x30, 0x22, func_020524a8(desc), 0);
    }
    func_02051b54(0, 0, -1);
    o->text     = func_0205161c(o->text, 0x30, 0x30, 0xC7, func_020524a8(o->f40[idx]->name + 0x336), 0);
    o->f30->pos = o->icons[idx]->pos;
    o->f30->flags &= ~1;
    o->f34->flags &= ~1;
    func_0203f1ac(0x8A5, 0x50, 0x10);
    o->sel = idx;
}
