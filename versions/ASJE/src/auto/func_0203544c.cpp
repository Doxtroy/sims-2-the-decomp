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
    Fx32 &operator+=(const Fx32 &b) {
        v += b.v;
        return *this;
    }
    Fx32 operator+(const Fx32 &b) const {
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
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool Less(s32 b) const {
        return v < b;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3((x - b.x).v, (y - b.y).v, (z - b.z).v);
    }
};

struct Icon {
    void *obj;
    u16 active : 1;
    u16 kind : 4;
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 padE[0x78 - 0xe];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    u8 padDD[0x128 - 0xdd];
    u8 props[0x214 - 0x128];
    Icon icon;

    const Vec3 &GetPos() const {
        return pos;
    }
    void SetRot(const Vec3 &r) {
        if (!(r == rot)) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetRotY(Fx32 ry) {
        SetRot(Vec3(rot.x, ry, rot.z));
    }
};

struct Node {
    Ent *ent;
    Node *next;
};

struct List {
    u8 p[0x34];
};

struct Room {
    s16 f0;
    s16 angle;
};

struct Target {
    Ent *ent;
    u16 time;
};

struct Self {
    u8 pad0[4];
    Ent *player;
    u8 pad8[0x28 - 8];
    Room *room;
    u8 pad2c[4];
    Fx32 baseAngle;
    Target targets[4];
};

extern "C" {
extern s32 data_027e0000;
extern List data_027e0014[];
extern u8 *data_0213e2f4;
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
extern Fx32 data_027e111c;
extern Fx32 data_027e1130;
Node *func_020455a4(List *);
Fx32 func_01ffc22c(const Vec3 &);
void func_02018af8(void *, s32, void *, s32);
s32 func_020f5fdc(s32, s32);
void func_02088598(Icon *, Ent *, s32, s32, u16);
}

static inline Fx32 Same(const Fx32 &a) {
    return a;
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f5fdc(y.v, x.v));
}

static inline Fx32 GetAngle(const Vec3 &d) {
    Fx32 a = Atan2(d.x, d.z);
    a += data_027e111c;
    return a;
}

static inline Fx32 Wrap(Fx32 a) {
    while (a.v < data_027e1104.v) {
        a.v += data_027e110c.v;
    }
    while (a.v > data_027e110c.v) {
        a.v -= data_027e110c.v;
    }
    return a;
}

/* Turns the player by the room angle, then registers up to 4 nearby actors that the player is facing. */
extern "C" void func_0203544c(Self *self) {
    u8 i;
    Fx32 off = Same(Fx32(-self->room->angle << 12) * Fx32(0x47));
    self->player->SetRotY(self->baseAngle + off);
    for (Node *n = func_020455a4(&data_027e0014[data_027e0000]); n != NULL; n = n->next) {
        Ent *e = n->ent;
        if (e->type == 2 && *(s32 *) (data_0213e2f4 + e->id * 0x2c + 0x21ec) == 9) {
            if (func_01ffc22c(e->GetPos() - self->player->GetPos()) < Fx32(0x9c4000)) {
                u8 a = 0;
                func_02018af8(e->props, 0x49, &a, 2);
                if (a == 0) {
                    u8 b = 0;
                    func_02018af8(e->props, 0x47, &b, 2);
                    if (b != 0) {
                        u8 c = 1;
                        func_02018af8(e->props, 0x48, &c, 2);
                        if (c == 0) {
                            Vec3 d2  = self->player->GetPos() - e->GetPos();
                            Fx32 ang = GetAngle(d2);
                            Fx32 cur = self->player->rot.y;
                            ang      = Wrap(ang);
                            cur      = Wrap(cur);
                            if ((cur - ang).Less(data_027e1130.v) && cur - ang > Fx32(-data_027e1130.v)) {
                                for (i = 0; i < 4; i++) {
                                    if (self->targets[i].ent == NULL && e->icon.active != 1) {
                                        self->targets[i].time = 0x3c;
                                        func_02088598(&e->icon, e, 4, 3, self->targets[i].time);
                                        self->targets[i].ent = e;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
