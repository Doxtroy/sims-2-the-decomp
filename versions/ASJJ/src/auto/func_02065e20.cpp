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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Box {
    Fx32 v[6];
};

struct Tri;

struct Hit {
    Tri *tri;
    s32 f4;
    Fx32 dist;
    bool Ok() const {
        return dist < Fx32(0x2000);
    }
};

struct Col {
    u8 pad[0x38];
    void *mesh;
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pade[0x78 - 0xe];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0xdc - 0x90];
    u8 dirty;

    void SetPosDirect(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
};

struct World {
    u8 pad[0xf8];
    Ent *player;
    Col *col;
    Ent *GetPlayer() const {
        return player;
    }
};

struct Msg {
    u8 raw[0x10];
};

extern "C" {
extern s32 data_027e0000;
extern World *data_0213e0a8;
extern s32 data_02139a84;
void func_01ffbf5c(Vec3 *v, const Fx32 &a);
Ent *func_02086d00(World *, Ent *, s32, s32, Fx32, s32, s32);
void func_020d95ec(Box *out, const Vec3 *c, const Vec3 *h);
void func_01ffc54c(void *mesh, Box *b, const Vec3 *dir, Hit *hit);
void func_0204811c(s32, s32, s32, s32, s32, s32);
void func_0203a6e4(Msg *);
s32 func_020d54a8(s32);
void func_020117e8(Ent *, s32, Msg *, void *);
void func_02018ac4(Msg *);
}

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

static inline void MakeBox(Box *b, const Vec3 &c, const Vec3 &h) {
    func_020d95ec(b, &c, &h);
}

static inline void MoveDirect(Ent *e, const Vec3 &p) {
    e->SetPosDirect(p);
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

/* Switches the current engine (0 or 1). */
static inline void Flip() {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

/* Moves the player 5 units forward to look for entities of type 11 (other than id 0x100) or 2 nearby and for a wall on
   the way, puts the player back, and starts the action (message 0x13) with a sound only when nothing is there. */
extern "C" void func_02065e20(void) {
    Flip();
    s32 blocked = 0;
    Vec3 rot    = data_0213e0a8->GetPlayer()->rot;
    Vec3 fwd(0, 0, 0x5000);
    func_01ffbf5c(&fwd, rot.y);
    Vec3 pos = Id(data_0213e0a8->GetPlayer()->pos);
    MoveDirect(data_0213e0a8->GetPlayer(), pos + fwd);
    Ent *near = func_02086d00(data_0213e0a8, data_0213e0a8->GetPlayer(), 0xb, -1, Fx32(0x19000), -1, 1);
    if (near != 0 && (near->type != 0xb || near->id != 0x100)) {
        blocked = 1;
    }
    if (blocked == 0) {
        if (func_02086d00(data_0213e0a8, data_0213e0a8->GetPlayer(), 2, -1, Fx32(0x19000), -1, 1) != 0) {
            blocked = 1;
        }
    }
    if (blocked == 0) {
        Vec3 cur = Id(data_0213e0a8->GetPlayer()->pos);
        Vec3 dir(0, 0, 0);
        Vec3 c = Id(pos);
        Box box;
        Hit hit;
        c.y += Fx32(0x2000);
        dir = cur - pos;
        MakeBox(&box, c, Vec3(0x1000, 0x1000, 0x1000));
        func_01ffc54c(data_0213e0a8->col->mesh, &box, &dir, &hit);
        if (hit.Ok()) {
            blocked = 1;
        }
    }
    Move(data_0213e0a8->GetPlayer(), pos);
    Flip();
    if (blocked == 0) {
        func_020d54a8(0x159);
        func_0204811c(data_02139a84, 0x24, 1, 0, 0, 0);
        Flip();
        Msg msg;
        func_0203a6e4(&msg);
        func_020117e8(data_0213e0a8->GetPlayer(), 0x13, &msg, 0);
        Flip();
        func_02018ac4(&msg);
    } else {
        func_020d54a8(0x160);
    }
}
