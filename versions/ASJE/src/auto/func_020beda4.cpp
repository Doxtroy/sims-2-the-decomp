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
    s32 Diff(Fx32 b) const {
        return v - b.v;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(Fx32 a, Fx32 b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2(s32 a, s32 b) {
        x.v = a;
        y.v = b;
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x.Diff(b.x), y.Diff(b.y));
    }
};

struct Cell {
    u16 a, b, c;
};

struct World;

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x50 - 8];
    Vec2 pos;
    u8 pad58[0x78 - 0x58];
    Vec2 grab;
    Vec2 touch;
    u8 pad88[0xa4 - 0x88];
    u32 attr;
    u8 pada8[0x110 - 0xa8];
    Cell cells[4];

    void SetPri(s32 pri) {
        for (s32 j = 0; j < 4; j++) {
            cells[j].c &= ~0xc00;
            cells[j].c |= pri << 10;
        }
    }
};

struct Ui {
    u8 pad0[0x94];
    u8 f94;
};

struct World {
    u8 pad0[0x59];
    u8 f59;
    u8 f5a;
    u8 f5b;
    u8 pad5c[0xe4 - 0x5c];
    Spr *items[14];
    s32 f11c;
    s32 f120;
    Spr *cursor;
    Ui *ui;

    s32 TryLock() {
        s32 r = 0;
        if (f5b == 0) {
            r   = 1;
            f5b = 1;
        }
        return r;
    }
    void HideCursor() {
        cursor->flags &= ~1;
        f5a = 0;
    }
    void LowerAll() {
        for (s32 i = 0; i < 14; i++) {
            Spr *e = items[i];
            e->SetPri(3);
            e->attr = (e->attr & ~0xf000) | 0x9000;
        }
        HideCursor();
    }
};

struct Info {
    u8 pad0[8];
    u16 name;
};

struct Obj : Spr {
    World *world;
    u8 pad12c[0x134 - 0x12c];
    Info *info;
    u8 pad138[0x144 - 0x138];
    Vec2 off;
    s32 f14c, f150, f154, f158, f15c, f160, f164;
    u8 f168, f169, f16a, f16b, f16c, f16d, f16e, f16f, f170;
};

extern "C" {
void func_020d5880(s32);
void func_0203f0cc(s32, s32, s32);
void func_02050ab8(s32, s32, s32);
u8 *func_020521e0(s32);
s32 func_020512c0(s32, s32, s32, u8 *, s32);

void func_020beda4(Obj *o) {
    o->f16f = 0;
    if (o->f16d == 0) {
        return;
    }
    if (o->f16e == 0) {
        return;
    }
    if (o->f169 == 0 && o->f170 == 0) {
        if (o->touch.x < Fx32(0x28000)) {
            return;
        }
        if (o->touch.x > Fx32(0xd8000)) {
            return;
        }
        if (o->touch.y < Fx32(0x18000)) {
            return;
        }
        if (o->touch.y > Fx32(0x94000)) {
            return;
        }
    }
    o->f170 = 0;
    if (o->world->TryLock() == 0) {
        return;
    }
    func_020d5880(0x16a);
    o->f16f       = 1;
    o->world->f59 = 1;
    o->world->LowerAll();
    o->SetPri(2);
    o->attr = (o->attr & ~0xf000) | 0xb000;
    if (o->f169 != 0 && o->f16e == 0) {
        func_0203f0cc(0x1799, 0x80, 0x10);
        o->world->cursor->pos = o->pos;
        o->world->f5a         = 1;
    } else {
        o->world->cursor->flags &= ~1;
        o->world->f5a = 0;
    }
    u16 id = o->info->name;
    func_02050ab8(6, 1, 0x18);
    func_02050ab8(6, 2, 0x18);
    func_020512c0(1, 0x80, 8, func_020521e0(id), 1);
    World *w   = o->world;
    w->f11c    = 0;
    w->ui->f94 = 0;
    o->f154    = o->f14c;
    o->f158    = o->f150;
    o->f160    = o->f15c;
    o->off     = o->pos - o->grab;
    o->f16c    = 0;
}
}
