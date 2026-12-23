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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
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
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Mtx44;

struct Slot {
    s32 f0;
    Vec3 pos;
};

struct SlotList {
    u8 pad0[0xc];
};

extern "C" {
void func_020f5678(Mtx44 *);
void func_020f5a58(Mtx44 *, Mtx44 *, s32, s32, s32);
void func_01ffba84(Mtx44 *, Vec3 *);
void func_01ffb98c(Vec3 *, Mtx44 *, Vec3 *);
s32 func_020f5fdc(s32, s32);
s64 func_0210f7cc(s64, s64);
Slot *func_0200b828(SlotList *, s32, s32);
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        func_020f5678(this);
    }
    void Scale(const Vec3 &s) {
        func_020f5a58(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Vec3 *r) {
        func_01ffba84(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Ent {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    u8 pad4[0x24 - 4];
    SlotList slots;
    u8 pad30[0x78 - 0x30];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;

    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    Mtx44 *GetMtx() {
        if (dirty == 1) {
            dirty = 0;
            mtx.Identity();
            mtx.Scale(GetScale());
            mtx.Rotate(&rot);
            mtx.SetTrans(GetPos());
        }
        return &mtx;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Game {
    u8 pad0[0xf8];
    Ent *player;
};

struct World {
    u8 pad0[0x12];
    volatile u8 f12; /* volatile: only known way to get the original load order in func_02075d74 */
    u8 f13;
    u8 pad14[4];
    u8 f18[4];
};

struct Cam {
    u8 pad0[0x2b0];
    Fx32 yaw;
};

struct Self {
    u8 pad0[8];
    s32 state;
};

struct Msg26 {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[8];
};

struct Msg03 {
    u8 pad0[0x30];
    u16 f30;
    u8 pad32[3];
    u8 f35;
    u8 pad36[6];
};

struct Msg21 {
    u8 pad0[0x10];
    Ent *f10;
    u16 f14;
    s32 f18;
};

struct Msg3d {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[8];
};

struct Msg08 {
    u8 pad0[0x1c];
    u16 f1c;
    u8 pad1e[0x2c - 0x1e];
    s32 f2c;
    u16 f30;
    u8 pad32[0x48 - 0x32];
};

extern "C" {
extern Game *data_0213e440;
extern World *data_0213e2f4;
extern Cam data_02139e74;
void func_02083438(void *, Ent *);
Ent *func_02086da0(Game *, Ent *, s32, s32, Fx32, s32, s32);
void func_02026b70(void *);
void func_0201d0ac(void *);
void func_0202693c(void *);
void func_02027650(void *);
void func_02034ed0(void *);
void func_020117e8(Ent *, s32, void *, s32);
void func_02018acc(void *);
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f5fdc(y.v, x.v));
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

static inline Fx32 RadToDeg(Fx32 a) {
    return Fx32(func_0210f7cc((s64) a.v * 0xb4000, 0x3243));
}

/* State 0x10: turns the camera to face away from actor 0xb3, moves the player to that actor's slot 2 and
   queues the player's message sequence. */
extern "C" void func_02075d74(Self *self) {
    Ent *player = data_0213e440->player;
    func_02083438(data_0213e2f4->f18, player);
    if (self->state != 0x10) {
        return;
    }
    Ent *npc = func_02086da0(data_0213e440, player, 11, 0xb3, 0x384000, -1, 1);
    if (npc == 0) {
        return;
    }
    Vec3 v(0, 0, -0xa000);
    Vec3 out;
    func_01ffb98c(&out, npc->GetMtx(), &v);
    Vec2 d(0, 0);
    d.x               = out.x - npc->pos.x;
    d.y               = out.z - npc->pos.z;
    Fx32 ang          = Atan2(d.y, d.x);
    ang               = Wrap(ang);
    data_02139e74.yaw = RadToDeg(ang);
    npc->v2();
    Slot *slot = func_0200b828(&npc->slots, 2, 0x7fffffff);
    player->SetPos(slot->pos);

    Msg26 m26;
    Msg03 m03;
    Msg08 m08;
    Msg21 m21;
    Msg3d m3d;
    func_02026b70(&m26);
    func_0201d0ac(&m03);
    func_0202693c(&m08);
    func_02027650(&m21);
    m21.f10 = npc;
    m21.f14 = 0x20;
    m21.f18 = 0x88;
    m21.f10 = npc;
    func_020117e8(player, 0x21, &m21, 0);
    m26.f10 = 0;
    func_020117e8(player, 0x26, &m26, 0);
    u8 prev = data_0213e2f4->f12;
    if (data_0213e2f4->f13 != prev) {
        func_02034ed0(&m3d);
        m3d.f10 = data_0213e2f4->f13;
        func_020117e8(player, 0x3d, &m3d, 0);
        func_02018acc(&m3d);
    }
    m03.f30 = 0xa8;
    m03.f35 = 0;
    func_020117e8(player, 3, &m03, 0);
    m08.f1c = 10;
    m08.f2c = 0;
    m08.f30 = 0xa6;
    func_020117e8(player, 8, &m08, 0);
    m21.f14 = 0x20;
    m21.f18 = 0x87;
    func_020117e8(player, 0x21, &m21, 0);
    m08.f1c = 0x1e;
    m08.f30 = 0xa6;
    m08.f2c = 0;
    func_020117e8(player, 8, &m08, 0);
    m26.f10 = 2;
    func_020117e8(player, 0x26, &m26, 0);
    func_02018acc(&m21);
    func_02018acc(&m08);
    func_02018acc(&m03);
    func_02018acc(&m26);
}
