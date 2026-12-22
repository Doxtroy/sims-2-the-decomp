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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pad1[0x78 - 0xe];
    Vec3 pos;
    const Vec3 &Pos() const {
        return pos;
    }
};

struct Node {
    Ent *ent;
    Node *next;
};

struct List {
    u8 pad[0x34];
};

struct Near {
    Ent *ent;
    Fx32 dist;
    s32 unk8;
    u8 next;
};

struct NearList {
    Near e[32];
    u8 count;
    u8 head;
};

inline Fx32 HalfSq(const Fx32 &a) {
    s32 x = a.v;
    return Fx32((s32) (((s64) x * x) >> 13));
}

extern "C" {
extern s32 data_027e0000;
extern List data_027e0014[];
Node *func_020455a4(List *l);
Fx32 func_01ffc1ac(const Vec3 *v, s32 sh);

/* Collects up to 32 entities within `range` of `target` into `out`, linked by increasing distance. */
void func_020868e4(void *self, Ent *target, Fx32 range, NearList *out, s32 wantType, s32 wantId) {
    Ent *e;
    Node *n;
    if (target == 0) {
        return;
    }
    range      = HalfSq(range);
    out->head  = 0xff;
    out->count = 0;
    for (n = func_020455a4(&data_027e0014[data_027e0000]); n != 0 && out->count < 0x20; n = n->next) {
        s32 ok;
        s32 ip;
        s32 f;
        u16 type;
        u16 id;
        u16 t;
        e    = n->ent;
        type = e->type;
        id   = e->id;
        ok   = 1;
        if (type != 2 && type != 13) {
            ip = 0;
            if (type == 11) {
                f = 1;
                t = id + 0xFF06;
                if (t <= 5) {
                    if ((1 << t) & 0x23) {
                        f = 0;
                    }
                }
                if (f != 0) {
                    ip = 1;
                }
            }
            if (ip == 0) {
                ok = 0;
            }
        }
        if (ok != 0 && (type != target->type || id != target->id) && (wantType == -1 || wantType == type) &&
            (wantId == -1 || wantId == id)) {
            Vec3 d   = e->Pos() - target->Pos();
            Fx32 len = func_01ffc1ac(&d, 1);
            if (len < range) {
                u8 prev = 0xff;
                u8 cur  = out->head;
                if (cur != 0xff) {
                    Fx32 dist;
                    dist = out->e[cur].dist;
                    while (dist < len) {
                        prev = cur;
                        cur  = out->e[cur].next;
                        if (cur == 0xff) {
                            break;
                        }
                        dist = out->e[cur].dist;
                    }
                }
                out->e[out->count].dist = len;
                out->e[out->count].ent  = e;
                if (prev == 0xff) {
                    out->e[out->count].next = out->head;
                    out->head               = out->count;
                } else {
                    out->e[prev].next       = out->count;
                    out->e[out->count].next = cur;
                }
                out->count++;
            }
        }
    }
}
}
