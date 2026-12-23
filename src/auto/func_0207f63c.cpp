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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 12;
    }
};

static inline Fx32 operator+(Fx32 a, s32 b) {
    return Fx32(a.v + b);
}

struct Vec3 {
    s32 x, y, z;
};

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

struct Thing {
    u8 pad[0x128];
    u8 f128[8];
};

struct Slot {
    u8 pad[0x10];
    s32 state;
    u8 pad14[6];
    u8 type;
    u8 pad1b[9];
    Thing *thing;
    u8 pad28[4];
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
};

struct World {
    u8 pad[0xf8];
    s32 player;
};

struct Rate {
    Fx32 mul;
    s32 f4[4];
};

struct MsgS {
    u16 a;
    u8 b;
    u8 c;
    u16 d;
    u8 e;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 5;
};

struct Msg {
    union {
        MsgS s;
        s32 w[2];
    };
};

extern "C" {
extern u8 *data_0213e434;
extern World *data_0213e580;
extern s32 data_02139fa4;
extern s32 data_027e0000;
extern Rate data_02132910[];
s32 func_0207fcfc(O *o, s32 idx);
s32 func_0204cbb4(s32, s32);
void func_020509e8(s32, s32);
void func_02018af8(void *, s32, Vec3 *, s32);
void func_02048108(s32, s32, s32, s32, s32, s32);

static inline void Swap(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void SendMsg(s32 pl, u8 e, u16 id) {
    Msg m;
    m.s.d  = 0x58;
    m.s.e  = e;
    m.s.f0 = 0;
    m.s.f1 = 0;
    m.s.f2 = 1;
    m.s.a  = id;
    m.s.b  = 0;
    m.s.c  = 0;
    func_02048108(data_02139fa4, 0xe, 1, pl, m.w[0], m.w[1]);
}

void func_0207f63c(O *o, s32 idx) {
    u8 i;

    if (o->slots[idx].state != 2) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (idx == o->e[i].slot) {
            s32 d = func_0207fcfc(o, i) * o->e[i].cnt;
            Thing *t;
            switch (o->slots[o->e[i].slot].type) {
                case 4:
                    d = (Fx32(d << 12) * (data_02132910[o->e[i].slot].mul + 0x1199)).Int();
                    break;
                case 1:
                    d = (Fx32(d << 12) * Fx32(0x800)).Int();
                    break;
                case 3:
                    d = (Fx32(d << 12) * (data_02132910[o->e[i].slot].mul + 0x10cc)).Int();
                    break;
                case 2:
                    d = (Fx32(d << 12) * (data_02132910[o->e[i].slot].mul + 0x1333)).Int();
                    break;
                case 0:
                default:
                    d = (Fx32(d << 12) * (data_02132910[o->e[i].slot].mul + 0x1266)).Int();
                    break;
            }
            ((Money *) (data_0213e434 + 0x2F60))->Add(d);
            o->slots[idx].state = 0;
            Swap();
            t = o->slots[o->e[i].slot].thing;
            if (t != 0) {
                Vec3 v;
                u8 type;
                s32 id;
                v.x = 0;
                v.y = 0;
                v.z = 0x48000;
                func_02018af8(t->f128, 0x1f, &v, 2);
                type = o->slots[idx].type;
                if (type > 4) {
                    type = 0;
                }
                id = 0x9d7 + type * 3 + func_0204cbb4(0, 2);
                func_020509e8(d, 2);
                SendMsg(data_0213e580->player, idx, id);
            }
            Swap();
            o->e[i].slot = 0x3f;
            o->e[i].kind = 0x21;
            return;
        }
    }
}
}
