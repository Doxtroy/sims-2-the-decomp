/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Ent {
    s32 kind;
    u8 pad4;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    u8 pad[0x9e4];
    Ent e[1];
};

struct Item {
    u8 id;
    u8 pad[3];
};

struct Grp {
    Item items[21];
    s32 n;
};

struct Game {
    u8 pad[0x68];
    s32 f68;
    u8 pad6c[0x41f8 - 0x6c];
    Grp grp[1];
};

extern "C" {
s32 func_020733f0(Grp *g);
Fx32 func_02077aac(s32 kind);
s32 func_02073f8c(s32 kind);
u8 *func_0208afd0(s32 id);
extern Game *data_0213e434;

s32 func_0207fcfc(O *o, s32 idx) {
    Fx32 t;
    s32 b;
    u16 bonus;
    u16 sum;
    u8 i;
    u16 k;
    u16 n;
    s32 r;

    func_020733f0(data_0213e434->grp);
    b = 0;
    switch (o->e[idx].kind) {
        case 0x1d:
            b = 400;
            break;
        case 0xf:
            b = 600;
            break;
        case 0x12:
            b = 700;
            break;
        case 8:
            b = 800;
            break;
        case 0x14:
            b = 1000;
            break;
    }
    bonus = b;
    t     = func_02077aac(o->e[idx].kind);
    sum   = 0;
    k     = func_02073f8c(o->e[idx].kind);
    for (i = 0; i < data_0213e434->grp[k].n; i++) {
        sum += *(s16 *) (func_0208afd0(data_0213e434->grp[k].items[i].id) + 0xe);
    }
    n = (Fx32(sum << 12) * Fx32(20)).Int();
    r = bonus + t.Int() + n * o->e[idx].cnt;
    if (data_0213e434->f68 != 0) {
        return r;
    }
    return (Fx32(r << 12) * Fx32(0x10cc)).Int();
}
}
