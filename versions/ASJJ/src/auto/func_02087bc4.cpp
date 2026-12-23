/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    void SetX(Fx32 a) {
        x = a;
    }
    void SetZ(Fx32 a) {
        z = a;
    }
    void SetXZ(const Vec3 &p) {
        SetX(p.x);
        SetZ(p.z);
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Obj {
    u8 pad[0x78];
    Vec3 pos;
};

struct Mgr {
    u8 pad[0xf4];
    s32 mode;
};

// The position of the object on the ground plane, at the height of the tile.
static inline void Flatten(Vec3 &out, const Vec3 &pos, const Vec3 &tile) {
    out.y = tile.y;
    out.SetXZ(pos);
}

extern "C" {
extern s32 data_027e1124;
extern s32 data_0213df5c;
extern s8 data_02121c58[];
extern s8 data_02121c64[];
s32 func_020646f8(s32, s32);
void func_02064720(s32, s32, s32);

void func_02087bc4(Mgr *m, Obj *o) {
    s32 id  = 0x4a;
    s32 n   = 3;
    s8 *tbl = data_02121c58;
    s32 i;
    if (m->mode == 3) {
        tbl = data_02121c64;
        n   = 4;
        id  = 0x4d;
    }
    for (i = 0; i < n; i++, tbl += 3, id++) {
        if (func_020646f8(data_0213df5c, id) == 0) {
            Vec3 tile;
            Vec3 flat;
            const Vec3 &pos = o->pos;
            tile.x.v        = tbl[0] << 12;
            tile.y.v        = data_027e1124;
            tile.z.v        = tbl[2] << 12;
            Flatten(flat, pos, tile);
            if (flat == tile) {
                func_02064720(data_0213df5c, id, 1);
            }
        }
    }
}
}
