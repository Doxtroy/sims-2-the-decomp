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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool IsNeg() const {
        return *this < Fx32(0);
    }
};

static inline Fx32 Abs(const Fx32 &a) {
    if (a.IsNeg()) {
        return -a;
    }
    return a;
}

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
    const Vec2 &Ref() const {
        return *this;
    }
    Vec2 operator+(const Vec2 &b) const {
        Fx32 ny = y + b.y;
        Fx32 nx = x + b.x;
        return Vec2(nx.v, ny.v);
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2((x - b.x).v, (y - b.y).v);
    }
    Vec2 operator*(const Fx32 &s) const {
        return Vec2((x * s).v, (y * s).v);
    }
    Vec2 &operator*=(const Fx32 &s) {
        Copy(*this * s);
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec2 XZ() const {
        Vec2 r;
        r.x = x;
        r.y = z;
        return Vec2(r.x.v, r.y.v);
    }
};

/* Model bounding box, in units of `scale` */
struct MdlInfo {
    u8 pad0[0x18];
    s16 boxX, boxY, boxZ;
    s16 boxW, boxH, boxD;
    Fx32 scale;
};

struct MdlSet {
    u8 pad0[0xe];
    u16 ofsEntry;
};

struct Slot {
    s32 f0;
    Vec3 pos;
    u8 f10;
    u8 type;
};

struct SlotList {
    s32 a, b;
};

struct Slots {
    SlotList *e;
    u8 pad4[6];
    u8 count;
};

struct Spr {
    u8 pad0[0xa];
    u16 id;
    u8 padc[0x68 - 0xc];
    Slots slots;
    u8 pad74[0x1a8 - 0x74];
    MdlSet *mdl;
};

struct Info {
    u8 pad0[0x10];
    s16 f10;
};

struct Mgr {
    u8 pad0[0x2e0];
    s32 current;
};

struct Game {
    u8 pad0[0x41f8];
    Mgr mgr;
};

struct World {
    u8 pad0[0xf4];
    s32 mode;
};

struct Obj {
    void *vt;
    Spr *spr;
    s32 count;
    s32 cur;
    u8 keys[4];
    s32 f14;
    u8 pad18[4];
    u8 f1c;
    s32 w;
    s32 h;
    s32 f28;
    s32 f2c;
    s32 f30;
    Vec2 center;
    Vec2 shift;
    Vec2 half;

    void Add(u8 key) {
        s32 i;
        for (i = count; i > cur; i--) {
            keys[i] = keys[(u32) (i - 1)];
        }
        keys[cur] = key;
        cur++;
        count++;
    }
};

extern "C" {
extern u8 data_0213355c[];
extern u8 data_021335a8[];
extern Game *data_0213e434;
extern World *data_0213e580;
Info *func_0208afd0(s32);
Slot *func_02044a1c(SlotList *, s32);
}

/* Constructor: default actions of the object, then its footprint in tiles (4.0 units each) from the model's
   bounding box, grown so that it also covers the slot of type 2. */
extern "C" Obj *func_0208bb98(Obj *o, Spr *spr, s32 a2, s32 a3) {
    s32 i;
    MdlInfo *info;
    Slots *slots;
    MdlSet *mdl;

    o->vt         = data_0213355c;
    o->spr        = spr;
    o->count      = 0;
    o->cur        = 0;
    o->f14        = 0;
    o->f1c        = 1;
    o->vt         = data_021335a8;
    o->f28        = 0;
    o->f2c        = a2;
    o->f30        = a3;
    o->center.x.v = 0;
    o->center.y.v = 0;
    o->shift.x.v  = 0;
    o->shift.y.v  = 0;
    o->half.x.v   = 0;
    o->half.y.v   = 0;
    if (spr == 0) {
        return o;
    }
    o->f28   = func_0208afd0(spr->id)->f10;
    s32 cur  = data_0213e434->mgr.current;
    s32 flag = 0;
    if (spr->id >= 6 && spr->id <= 11) {
        flag = 1;
    }
    if (data_0213e580->mode == 9 || data_0213e580->mode == 5) {
        o->Add(1);
    }
    if (cur == -1) {
        return o;
    }
    if (!flag) {
        o->Add(1);
    }
    if (!flag) {
        o->Add(8);
    }
    o->cur     = 0;
    mdl        = spr->mdl;
    slots      = &spr->slots;
    info       = (MdlInfo *) ((u8 *) mdl + *(s32 *) ((u8 *) mdl + mdl->ofsEntry + 0xc) + 0x14);
    Fx32 scale = info->scale;
    Vec2 size(0, 0);
    size.x = Fx32(info->boxW);
    size.y = Fx32(info->boxD);
    size *= scale;
    o->center = Vec2(0, 0);
    for (i = 0; i < slots->count; i++) {
        if (func_02044a1c(&slots->e[i], 0)->type == 2) {
            o->center = func_02044a1c(&slots->e[i], 0)->pos.XZ();
            break;
        }
    }
    s32 hx   = (Abs(Fx32(info->boxX)) * scale).v;
    s32 hy   = (Abs(Fx32(info->boxZ)) * scale).v;
    o->shift = Vec2(0, 0);
    o->half  = Vec2(hx, hy);
    Vec2 d;
    d = (size - o->half + o->center).Ref();
    if (d.x < Fx32(0)) {
        size.x += -d.x;
        o->shift.x = -d.x;
    } else if (d.x > size.x) {
        size.x += d.x - size.x;
        o->shift.x = -(d.x - size.x);
    }
    if (d.y < Fx32(0)) {
        size.y += -d.y;
        o->shift.y = -d.y;
    } else if (d.y > size.y) {
        size.y += d.y - size.y;
        o->shift.y = -(d.y - size.y);
    }
    s32 w = size.x.v;
    s32 h = size.y.v;
    if (w & 0x3fff) {
        w += 0x4000 - (w & 0x3fff);
    }
    if (h & 0x3fff) {
        h += 0x4000 - (h & 0x3fff);
    }
    o->w = w >> 14;
    o->h = h >> 14;
    return o;
}
