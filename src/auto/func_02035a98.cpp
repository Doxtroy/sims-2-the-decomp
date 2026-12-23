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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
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
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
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

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    void Copy(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Rot &operator=(const Rot &b) {
        Copy(b);
        return *this;
    }
    bool operator==(const Rot &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
    bool operator!=(const Rot &b) const {
        return !(*this == b);
    }
};

struct Handler {
    virtual ~Handler();
};

struct Icon {
    void *obj;
    u16 active : 1;
    u16 kind : 4;
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u16 type;
    u8 padE[0x1c - 0xe];
    Ent *held;
    u8 pad20[0x78 - 0x20];
    Vec3 pos;
    Rot rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    u8 padDD[0x128 - 0xdd];
    u8 props[8];
    Handler *handler;
    u8 pad134[0x1f8 - 0x134];
    u16 playing : 1;
    u8 pad1fa[0x1fe - 0x1fa];
    u16 anim;
    u8 pad200[0x214 - 0x200];
    Icon icon;

    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPosY(Fx32 y) {
        SetPos(Vec3(pos.x, y, pos.z));
    }
    void SetY(const Fx32 &y) {
        SetPosY(y);
    }
    void ApplyRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetRot(const Rot &r) {
        ApplyRot(r);
    }
    void SetRotY(Fx32 ry) {
        SetRot(Rot(rot.x, ry, rot.z));
    }
};

struct Shared {
    u8 cmd;
    u8 pad1[3];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
};

struct Target {
    Ent *ent;
    s16 time;
};

struct Self {
    void *vt;
    Ent *player;
    u8 pad8[0x28 - 8];
    Shared *room;
    u8 camState;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    Fx32 baseAngle;
    Target targets[4];

    bool HasTargets() const {
        for (u8 i = 0; i < 4; i++) {
            if (targets[i].ent != NULL) {
                return true;
            }
        }
        return false;
    }
};

struct MsgAnim {
    u8 base[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    u16 anim;
    u8 rest[0x3c - 0x32];
};

struct Msg1e {
    u8 base[0x10];
    s32 f10;
    u8 f14;
};

struct Msg21 {
    u8 base[0x10];
    Ent *target;
    u16 kind;
    s32 f18;
};

struct WalkEvt {
    u8 base[0x10];
    Vec3 pos;
    Fx32 f1c;
    Fx32 f20;
    u8 pad24[2];
    u8 f26;
    u8 f27;
    u16 anim;
    u8 f2a;
};

struct World {
    u8 pad[0xf8];
    Ent *player;
};

struct Game {
    u8 pad[0x2158];
    u8 f2158;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 trig;
};

struct Cam;
extern "C" void func_020bb50c(Cam *);

struct Cam {
    u8 pad[0x264];
    s32 state;
    s32 prev;
    void SetState(s32 s) {
        prev  = state;
        state = s;
        func_020bb50c(this);
    }
};

extern "C" {
extern s32 data_027e0000;
extern Cam data_02139fb4;
extern World *data_0213e580;
extern Pad *data_02139e8c;
extern Game *data_0213e434;
void func_0203274c(Ent *, s32, s32);
s32 func_02031f40(Ent *, s32);
void func_02018af8(void *, s32, void *, s32);
void func_02088470(Icon *);
void func_02011090(Ent *, s32, s32, s32, u8);
void *func_0204688c(s32, s32, s32);
Ent *func_02014c30(void *, s32);
void func_0201d124(MsgAnim *);
void func_02019684(Msg1e *);
void func_020276c8(Msg21 *);
void func_0201a49c(WalkEvt *);
void func_020117e8(Ent *, s32, void *, Self *);
void func_02018acc(void *);
void func_02035314(Self *);
void func_02035138(Self *);
void func_02034f90(Self *);
void func_02035938(Self *);
void func_020354c4(Self *);
Ent *func_02086e18(World *, Ent *, s32, s32, Fx32, s32, s32);
void func_02010f18(Ent *, Vec3 *, s32);
u32 func_0200aac4(Ent *, s32);
}

static inline void Toggle() {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void Destroy(Handler *h) {
    delete h;
}

static inline Ent *FindNearest(Self *self) {
    return func_02086e18(data_0213e580, self->player, 2, -1, Fx32(0x64000), 9, 1);
}

/* Per-frame update: moves the player, expires the captured targets, then runs the command of the shared block
   (1 = take out the held item and start aiming, 3 = stop aiming and pull in the targets) and picks the player
   animation. */
extern "C" void func_02035a98(Self *self) {
    if (self->f2e == 0) {
        if (self->f2f != 0) {
            func_0203274c(self->player, 1, 0);
        } else {
            func_02031f40(self->player, 1);
        }
    }
    for (u8 i = 0; i < 4; i++) {
        if (self->targets[i].ent != NULL) {
            u8 done = 0;
            func_02018af8(self->targets[i].ent->props, 0x49, &done, 2);
            if (done != 0) {
                func_02088470(&self->targets[i].ent->icon);
                self->targets[i].ent = 0;
            } else if (self->targets[i].time-- <= 0) {
                self->targets[i].ent = 0;
            }
        }
    }
    Toggle();
    u8 cmd = self->room->cmd;
    Toggle();
    if (cmd == 1) {
        self->camState = data_02139fb4.state;
        data_02139fb4.SetState(8);
        self->f2e = 1;
        func_02011090(self->player, 0x98, 0, 1, 0);
        self->baseAngle = self->player->rot.y;
        Ent *p          = (Ent *) func_0204688c(0x214, 3, 4);
        if (p != NULL) {
            p = func_02014c30(p, 0x10e);
        }
        self->player->held = p;
        self->player->held->flags &= ~4;
    } else if (cmd == 3) {
        data_02139fb4.SetState(9);
        self->f2e = 0;
        self->player->SetRotY(self->baseAngle);
        if (self->HasTargets()) {
            Toggle();
            self->room->f9 = 1;
            Toggle();
            MsgAnim anim;
            func_0201d124(&anim);
            anim.anim = 0x9a;
            anim.f10  = 0x109;
            func_020117e8(self->player, 3, &anim, self);
            anim.f10           = -1;
            Ent *held          = self->player->held;
            self->player->held = 0;
            func_02011090(held, 3, 0, 1, 0);
            held->SetY(self->player->pos.y + Fx32(0xa000));
            Msg1e m1e;
            Msg21 m21;
            func_02019684(&m1e);
            func_020276c8(&m21);
            func_020117e8(held, 0x1e, &m1e, 0);
            for (u8 i = 0; i < 4; i++) {
                if (self->targets[i].ent != NULL) {
                    WalkEvt walk;
                    func_0201a49c(&walk);
                    m21.target = self->targets[i].ent;
                    m21.kind   = 0x45;
                    func_020117e8(held, 0x21, &m21, self);
                    walk.pos = self->targets[i].ent->GetPos();
                    walk.pos.y += Fx32(0xa000);
                    walk.f27 = 0;
                    walk.f20 *= Fx32(0x4000);
                    func_020117e8(held, 6, &walk, self);
                    func_02018af8(self->targets[i].ent->props, 0x43, NULL, 2);
                    self->targets[i].ent = 0;
                    func_02018acc(&walk);
                }
            }
            func_02018acc(&m21);
            func_02018acc(&m1e);
            func_02018acc(&anim);
        } else {
            if (self->player->held != NULL) {
                self->player->held->flags |= 0x82;
                if (self->player->held->handler != NULL) {
                    Destroy(self->player->held->handler);
                    self->player->held->handler = 0;
                }
                self->player->held = 0;
            }
        }
    }
    func_02035314(self);
    func_02035138(self);
    func_02034f90(self);
    Toggle();
    u8 f7 = self->room->f7;
    u8 f8 = self->room->f8;
    Toggle();
    if (f7 != 0) {
        func_02035938(self);
    }
    if (f8 != 0) {
        Ent *e = FindNearest(self);
        if (e != NULL) {
            func_02010f18(self->player, &e->pos, 0);
            MsgAnim anim;
            func_0201d124(&anim);
            anim.anim = 0x9b;
            func_020117e8(self->player, 3, &anim, self);
            func_02018af8(e->props, 0x46, NULL, 2);
            func_02018acc(&anim);
        }
    }
    if (self->f2e != 0) {
        func_020354c4(self);
    }
    if (self->f2d == 0 && self->f2e == 0) {
        if (data_02139e8c->trig & 2) {
            data_0213e434->f2158 = !data_0213e434->f2158;
        }
        if (data_02139e8c->held & 0xf0) {
            if (data_0213e434->f2158 == 0) {
                func_02011090(self->player, func_0200aac4(self->player, 0), 1, 0, 0);
            } else {
                func_02011090(self->player, func_0200aac4(self->player, 5), 1, 0, 0);
            }
        } else {
            func_02011090(self->player, func_0200aac4(self->player, 1), 1, 0, 0);
        }
    } else if (self->f2d == 0 && self->f2e != 0) {
        Ent *pl = self->player;
        if (pl->playing == 1 && (pl->anim == 0x98 || pl->anim == 0x9a)) {
            func_02011090(pl, 0x99, 1, 0, 0);
        }
    }
}
