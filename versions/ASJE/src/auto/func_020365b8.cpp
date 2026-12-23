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
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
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
    Vec3(const Vec3 &b) {
        *this = b;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x.v += b.x.v;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 &operator-=(const Vec3 &b) {
        x.v -= b.x.v;
        y -= b.y;
        z -= b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0x90 - 0x84];
    Vec3 scale;
    u8 pad9c[0xdc - 0x9c];
    u8 dirty;
    u8 paddd[0x14c - 0xdd];
    u8 f14c[4];

    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    void SetScale(const Vec3 &s) {
        if (s != scale) {
            scale = s;
            dirty = 1;
        }
    }
};

static inline void Scale(Actor *a, const Vec3 &s) {
    a->SetScale(s);
}

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x13 - 8];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Actor *target;
    u8 state;
};

struct World {
    u8 pad[0xf8];
    s32 player;
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x10];
    Actor *target;
    u8 pad24[0xc];
    u16 anim;
    u8 pad32;
    u8 loop;
    u8 pad34[2];
    u8 f36;
    u8 pad37[5];
};

struct Msg21 {
    u8 base[0x10];
    Actor *target;
    u16 kind;
    u8 pad16[6];
};

struct Msg22 {
    u8 base[0x10];
    u16 kind;
    u8 pad12[0x12];
};

struct Msg23 {
    u8 base[0x18];
};

struct Msg08 {
    u8 base[0x4c];
};

struct Msg10 {
    u8 base[0x10];
    u8 pad10[0x18];
    Actor *target;
    u8 pad2c[4];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 pad28[0xc];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 pad14[4];
    Vec3 pos;
    u8 pad24[4];
};

extern "C" {
extern void *data_0213e2f4;
extern World *data_0213e440;

void func_0201d0ac(Msg03 *);
void func_02027650(Msg21 *);
void func_0201d4f4(Msg22 *);
void func_0201d7cc(Msg23 *);
void func_0202693c(Msg08 *);
void func_02019cdc(Msg10 *);
void func_0201c990(Msg1b *);
void func_020286c4(Msg2d *);
void func_020b9270(void *);
void func_020b908c(void *);
void func_020117e8(Actor *, s32, void *, s32);
void func_020645f4(void *, s32, s32);
void func_0200fb30(s32, s32, s32);
void func_02018acc(void *);

void func_020365b8(Obj *o) {
    Msg03 anim;
    Msg21 m21;
    Msg22 snd;
    Msg23 m23;
    Msg08 m08;
    Msg10 face;
    Msg1b move;
    Msg2d talk;

    func_0201d0ac(&anim);
    func_02027650(&m21);
    func_0201d4f4(&snd);
    func_0201d7cc(&m23);
    func_0202693c(&m08);
    func_02019cdc(&face);
    func_0201c990(&move);
    func_020286c4(&talk);
    switch (o->state) {
        case 0:
            o->state++;
            func_020b9270(o->owner->f14c);
            func_020b908c(o->owner->f14c);
            anim.anim = 0x57;
            anim.loop = 1;
            func_020117e8(o->owner, 3, &anim, 0);
            talk.pos  = o->owner->GetPos();
            talk.kind = 6;
            func_020117e8(o->owner, 0x2d, &talk, 0);
            snd.kind = 0x14b;
            func_020117e8(o->owner, 0x22, &snd, 0);
            anim.loop = 0;
            anim.anim = 0x53;
            func_020117e8(o->owner, 3, &anim, 0);
            snd.kind = 0x106;
            func_020117e8(o->owner, 0x22, &snd, 0);
            break;
        case 1: {
            Vec3 s = o->owner->GetScale();
            s += Vec3(0x88, 0x88, 0x88);
            Scale(o->owner, s);
            if (s.x >= Fx32(0x2000)) {
                o->state++;
                anim.anim = 0x57;
                anim.loop = 1;
                func_020117e8(o->owner, 3, &anim, 0);
                talk.pos  = o->owner->GetPos();
                talk.kind = 7;
                func_020117e8(o->owner, 0x2d, &talk, 0);
                m21.target = o->owner;
                m21.kind   = 0x3a;
                func_020117e8(o->owner, 0x21, &m21, 0);
                anim.anim = 0x2a;
                anim.loop = 1;
                func_020117e8(o->owner, 3, &anim, 0);
                anim.loop = 0;
                anim.anim = 0x58;
                func_020117e8(o->owner, 3, &anim, 0);
                anim.anim   = 0x29;
                anim.target = o->target;
                anim.f36    = 1;
                func_020117e8(o->owner, 3, &anim, 0);
                face.target = o->target;
                func_020117e8(o->owner, 0x10, &face, 0);
                move.pos   = o->target->GetPos();
                move.speed = Fx32(0xc000);
                func_020117e8(o->owner, 0x1b, &move, 0);
            }
            break;
        }
        case 2: {
            Vec3 s = o->owner->GetScale();
            s -= Vec3(0x88, 0x88, 0x88);
            Scale(o->owner, s);
            if (s.x <= Fx32(0x1000)) {
                func_020645f4(data_0213e2f4, 0x2d, 1);
                func_0200fb30(data_0213e440->player, 0, 0);
                o->done = 1;
            }
            break;
        }
    }
    func_02018acc(&talk);
    func_02018acc(&move);
    func_02018acc(&face);
    func_02018acc(&m08);
    func_02018acc(&m23);
    func_02018acc(&snd);
    func_02018acc(&m21);
    func_02018acc(&anim);
}
}
