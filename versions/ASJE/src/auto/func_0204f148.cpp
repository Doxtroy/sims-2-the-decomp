/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5d7c(s32, s32);

/* 20.12 fixed point */
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    s32 Diff(Fx32 b) const {
        return v - b.v;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5d7c(v, b.v));
    }
    s32 Round() const {
        return (v + 0x800) >> 12;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
    void Copy(const Vec2 &b) {
        x = b.x;
        y = b.y;
    }
    Vec2 &operator=(const Vec2 &b) {
        x.v = b.x.v;
        y   = b.y;
        return *this;
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x.Diff(b.x), y.Diff(b.y));
    }
    Vec2 operator+(const Vec2 &b) const {
        return Vec2((x + b.x).v, (y + b.y).v);
    }
    Vec2 operator*(const Fx32 &s) const {
        return Vec2((x * s).v, (y * s).v);
    }
};

/* BGnHOFS / BGnVOFS */
struct BgOffsetRegs {
    u16 x;
    u16 y;
};

/* Scrolling background layer: the object func_0204f4f4 builds and func_0204f028 (its `BgLayer`) draws */
struct ScrollBg {
    /* draws the map tiles [row, row + rows) x [col, col + cols) */
    typedef void (ScrollBg::*DrawFn)(s32 row, s32 rows, s32 col, s32 cols);

    u8 unk_00[0x18];
    BgOffsetRegs *regs; /* 0x18 */
    u8 unk_1c[0x24 - 0x1c];
    u8 affine; /* 0x24 */
    u8 unk_25[0x40 - 0x25];
    DrawFn draw; /* 0x40 */
    u8 unk_48[0x50 - 0x48];
    s32 oldCol; /* 0x50 */
    s32 oldRow; /* 0x54 */
    s32 col;    /* 0x58 */
    s32 row;    /* 0x5c */
    Vec2 prev;  /* 0x60 */
    Vec2 pos;   /* 0x68 */
    u8 unk_70[0x78 - 0x70];
    Vec2 from; /* 0x78 */
    Vec2 to;   /* 0x80 */
    s32 step;  /* 0x88 */
    s32 steps; /* 0x8c */
    u8 unk_90[0x94 - 0x90];
    u8 redraw;  /* 0x94 */
    u8 enabled; /* 0x95 */
};

static inline s32 Abs(s32 x) {
    return x < 0 ? -x : x;
}

/* Moves the layer one step towards its target, draws the map tiles that scrolled into view (all 32x32 after a
   long jump) and writes the hardware offsets. */
extern "C" void func_0204f148(ScrollBg *o) {
    s32 dy;
    s32 dx;

    if (o->enabled == 0) {
        return;
    }
    if (o->steps <= 0) {
        o->pos.Copy(o->to);
    } else {
        Fx32 t = Fx32(o->step++ << 12) / Fx32(o->steps << 12);
        o->pos = (o->to - o->from) * t + o->from;
        if (o->step >= o->steps) {
            o->step  = 0;
            o->steps = 0;
        }
    }
    o->col = o->pos.x.Round() / 8;
    o->row = o->pos.y.Round() / 8;
    if (o->redraw != 0 || Abs(dx = o->col - o->oldCol) >= 32 || Abs(dy = o->row - o->oldRow) >= 32) {
        (o->*o->draw)(o->row, 32, o->col, 32);
        o->redraw = 0;
    } else {
        s32 row  = o->row;
        s32 rows = 32;
        if (dy > 0) {
            (o->*o->draw)(o->oldRow + 32, dy, o->col, 32);
            rows = 32 - dy;
            row  = o->row;
        } else if (dy < 0) {
            (o->*o->draw)(o->row, -dy, o->col, 32);
            rows = dy + 32;
            row  = o->row - dy;
        }
        if (dx > 0) {
            (o->*o->draw)(row, rows, o->oldCol + 32, dx);
        } else if (dx < 0) {
            (o->*o->draw)(row, rows, o->col, -dx);
        }
    }
    o->oldRow = o->row;
    o->oldCol = o->col;
    if (o->affine == 0) {
        o->regs->x = o->pos.x.Round();
        o->regs->y = o->pos.y.Round();
    }
    o->prev.Copy(o->pos);
}
