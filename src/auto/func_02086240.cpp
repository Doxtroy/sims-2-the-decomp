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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool Gt(const Fx32 &b) const {
        return v > b.v;
    }
    bool Ge(const Fx32 &b) const {
        return v >= b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3(const Vec3 &b) {
        Set(b.x, b.y, b.z);
    }
    Vec3 &operator=(const Vec3 &b) {
        Set(b.x, b.y, b.z);
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Model {
    u8 pad[0x1c];
    u8 visible;
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u16 type;
    u8 pad1[0x78 - 0xe];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0x130 - 0x90];
    Model *model;
    const Vec3 &Pos() const {
        return pos;
    }
};

struct Spot {
    u8 pad[4];
    Vec3 pos;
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
    Fx32 ang;
    u8 next;
};

struct NearList {
    Near e[32];
    u8 count;
    u8 head;
    u8 cur;
};

struct World {
    u8 pad[0xf4];
    s32 mode;
};

extern "C" {
extern s32 data_027e0000;
extern List data_027e0014[];
extern World *data_0213e580;
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
extern Fx32 data_027e1118;
extern Fx32 data_027e111c;
Node *func_0204561c(List *l);
Fx32 func_01ffc1ac(const Vec3 *v, s32 sh);
Spot *func_02014eac(Ent *, const Vec3 *);
Fx32 func_020872e4(void *, const Vec3 *, const Vec3 *);
s32 func_020f6118(s32, s32);
}

inline Fx32 HalfSq(const Fx32 &a) {
    s32 x = a.v;
    return Fx32((s32) (((s64) x * x) >> 13));
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f6118(y.v, x.v));
}

static inline Fx32 operator-(s32 a, Fx32 b) {
    return Fx32(a - b.v);
}

static inline Fx32 Angle(const Vec3 &d) {
    return Atan2(d.x, d.z);
}

/* Brings an angle into the range data_027e1104..data_027e110c (one full turn). */
static inline Fx32 Wrap(Fx32 a) {
    while (a.v < data_027e1104.v) {
        a.v += data_027e110c.v;
    }
    while (a.v > data_027e110c.v) {
        a.v -= data_027e110c.v;
    }
    return a;
}

/* Walks the list, sorted by angle, up to the entry that goes after `ang`. The volatile locals reproduce the stack
   copies of the original by-value comparison. */
static inline void Walk(NearList *out, const Fx32 &ang, u8 &prev, u8 &cur) {
    volatile s32 step;
    volatile s32 key;
    if (cur != 0xff) {
        key = ang.v;
        if (out->e[cur].ang.v < ang.v) {
            s32 a;
            s32 k;
            do {
                prev = cur;
                cur  = out->e[cur].next;
                if (cur == 0xff) {
                    break;
                }
                a    = out->e[cur].ang.v;
                k    = key;
                step = a;
            } while (a < k);
        }
    }
}

static inline Fx32 Abs(const Fx32 &a) {
    if (a < Fx32(0)) {
        return -a;
    }
    return a;
}

/* Whether an entity of this type and id must be in line of sight to be selectable. */
static inline s32 NeedsSight(u16 type, u16 id) {
    if (data_0213e580->mode == 0x1e) {
        return 0;
    }
    if (type == 2) {
        switch (id) {
            case 0x29:
            case 0x2a:
            case 0x2b:
            case 0x2c:
            case 0x2d:
            case 0x2e:
            case 0x2f:
            case 0x30:
            case 0x33:
            case 0x34:
                return 0;
            default:
                return 1;
        }
    }
    if (type == 11) {
        switch (id) {
            case 0x2:
            case 0x5:
            case 0x9:
            case 0xa:
            case 0xb:
            case 0xc:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x1d:
            case 0x1e:
            case 0x1f:
            case 0x21:
            case 0x26:
            case 0x27:
            case 0x2a:
            case 0x47:
            case 0x48:
            case 0x49:
            case 0x4a:
            case 0x4b:
            case 0x5e:
            case 0x65:
            case 0xa0:
            case 0xa2:
            case 0xa3:
            case 0xfd:
            case 0x101:
            case 0x102:
            case 0x128:
                return 0;
            default:
                return 1;
        }
    }
    return 0;
}

/* Collects up to 32 visible entities within `range` of `target` into `out`, linked by increasing angle, and picks the
   one the target is facing. */
extern "C" void func_02086240(void *self, Ent *target, Fx32 range, NearList *out) {
    Node *n;
    Ent *e;
    s32 found;
    if (target == 0) {
        return;
    }
    range      = HalfSq(range);
    out->head  = 0xff;
    out->count = 0;
    out->cur   = 0xff;
    found      = 0;
    Fx32 best  = data_027e110c;
    for (n = func_0204561c(&data_027e0014[data_027e0000]); n != 0 && out->count < 0x20; n = n->next) {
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
        if (ok != 0 && (type != target->type || id != target->id)) {
            Vec3 d   = e->Pos() - target->Pos();
            Fx32 len = func_01ffc1ac(&d, 1);
            if ((e->flags & 1) == 1 && e->model != 0 && e->model->visible != 0 && len < range) {
                if (NeedsSight(e->type, e->id)) {
                    Spot *s        = func_02014eac(e, &target->pos);
                    const Vec3 *sp = s != 0 ? &s->pos : &e->pos;
                    Vec3 p;
                    p        = *sp;
                    Fx32 hit = func_020872e4(self, &target->pos, &p);
                    if (hit != Fx32(0x2000)) {
                        continue;
                    }
                }
                Fx32 ang = Wrap(Angle(d));
                u8 prev  = 0xff;
                u8 cur   = out->head;
                Walk(out, ang, prev, cur);
                out->e[out->count].dist = len;
                out->e[out->count].ang  = ang;
                out->e[out->count].ent  = e;
                if (prev == 0xff) {
                    out->e[out->count].next = out->head;
                    out->head               = out->count;
                } else {
                    out->e[prev].next       = out->count;
                    out->e[out->count].next = cur;
                }
                Fx32 diff = Abs(ang - Wrap(target->rot.y));
                if (diff.Gt(data_027e111c)) {
                    diff = data_027e110c.v - diff;
                }
                if (diff.Ge(data_027e1118)) {
                    if (!found && diff <= best) {
                        out->cur = out->count;
                        best     = diff;
                    }
                    out->count++;
                } else {
                    if (found) {
                        if (len < best) {
                            out->cur = out->count;
                            best     = len;
                        }
                    } else {
                        out->cur = out->count;
                        best     = len;
                        found    = 1;
                    }
                    out->count++;
                }
            }
        }
    }
}
