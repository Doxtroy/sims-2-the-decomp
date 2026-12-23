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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    void Set(Fx32 ax, Fx32 ay, Fx32 az) {
        x.v = ax.v;
        y.v = ay.v;
        z.v = az.v;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        Set(ax, ay, az);
    }
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Obj;
struct Comp;

/* sprite resource holder */
struct Sprite {
    void *a;
    u8 *res;
    u8 pad8[8];
};

struct Track {
    u8 pad0[0x14];
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    Fx32 speed;
};

struct Player {
    u8 pad0[0x10];
};

struct Book {
    u8 pad[0xc];
};

struct Game {
    u32 flags;
    u8 pad4[0x18 - 4];
    Book book;
    u8 pad1c[0x41ec - 0x1c];
    u16 f41ec;
    u8 pad41ee[0x44bd - 0x41ee];
    u8 f44bd;
    u8 pad44be[0x4800 - 0x44be];
    s32 f4800;
};

struct Pose {
    s16 h[9];
};

extern "C" {
extern Game *data_0213df5c;
extern u8 data_02133048[];
extern u8 data_0212f8f8[];
extern u8 data_021330ec[];
extern u8 data_0212f864[];
extern u8 data_0212f88c[];
extern u16 data_02117a2c[];
extern u16 data_02117940[];
extern u16 data_021179a0[];
extern u16 data_02117980[];
extern u16 data_02117934[];
extern u16 data_02117954[];
extern u16 data_02117968[];
extern u16 data_021179cc[];
extern u16 data_021179fc[];

void func_02018ac4(void *);
void func_020bd6b8(void *, s32);
void func_020bd658(void *);
void func_020bd43c(void *, u32, s32, s32, s32);
void func_020bd42c(void *, s32);
void func_020bba14(void *, void *);
void func_020bb824(void *, s32, s32, s32, s32, s32);
s32 func_02044580(s32);
void *func_020468a0(s32, s32, s32);
Pose *func_0208aebc(s32);
s32 func_0204cbc0(s32, s32);
s32 func_020646f8(Game *, s32);
s32 func_02083a14(Book *);
s32 func_020839e8(Book *);
void func_0208ed24(Comp *, s32);
void func_0200b9d0(Player *, s32, s32);
Track *func_0200b8ac(Player *);
s32 func_020d516c(s32, const Vec3 *);
void func_020f08a8(u8 *, s32, s32);
void func_020117d0(Obj *, s32);
void *func_020117d8(Obj *, s32, void *, void *);
void func_02011090(Obj *, s32, s32, s32, s32);
void func_0202c3e0(void *);
void func_02030430(void *);
void func_0202e390(void *);
void func_0202a9d8(void *);
void func_0202c714(void *);
void func_020293a4(void *);
void func_0202e668(void *);
void func_0202bb04(void *);
void func_020316cc(void *);
void func_020300fc(void *);
void func_0202c19c(void *);
void func_0202cba4(void *);
void func_02030de8(void *);
void func_0202b75c(void *);
void func_0202f05c(void *);
void func_02029d30(void *);
void func_0202b49c(void *);
void func_0202e0d8(void *);
void func_020314e4(void *);
void func_0202da1c(void *);
void func_0202f65c(void *);
void func_0202d2a0(void *);
void func_0202fcd8(void *);
void func_02031bcc(void *);
void func_0202be2c(void *);
void func_02030274(void *);
void func_0201b020(void *);
Comp *func_0208d658(Comp *, Obj *, s32);
Comp *func_0208dc0c(Comp *, Obj *);
Comp *func_0208e014(Comp *, Obj *, s32);
Comp *func_0208e45c(Comp *, Obj *, s32);
Comp *func_0208e7cc(Comp *, Obj *);
Comp *func_0208ea08(Comp *, Obj *);
Comp *func_0208ec44(Comp *, Obj *);
Comp *func_0208eed8(Comp *, Obj *);
Comp *func_0208f110(Comp *, Obj *, s32);
Comp *func_0208f4a8(Comp *, Obj *, s32);
Comp *func_0208f834(Comp *, Obj *, s32);
Comp *func_0208f9c8(Comp *, Obj *);
Comp *func_020906cc(Comp *, Obj *);
Comp *func_02090bec(Comp *, Obj *, s32);
Comp *func_02090ce4(Comp *, Obj *, s32);
Comp *func_02090f68(Comp *, Obj *, s32, s32);
Comp *func_0209125c(Comp *, Obj *);
Comp *func_020916f8(Comp *, Obj *);
Comp *func_0209254c(Comp *, Obj *);
Comp *func_02092850(Comp *, Obj *, s32);
Comp *func_02092da0(Comp *, Obj *);
Comp *func_0209308c(Comp *, Obj *);
Comp *func_020938f8(Comp *, Obj *);
Comp *func_02093f00(Comp *, Obj *, s32);
Comp *func_0209436c(Comp *, Obj *, s32);
Comp *func_02094734(Comp *, Obj *);
Comp *func_0209491c(Comp *, Obj *, s32);
Comp *func_02094ad4(Comp *, Obj *);
Comp *func_02094d48(Comp *, Obj *, s32);
Comp *func_02095070(Comp *, Obj *);
Comp *func_020963ec(Comp *, Obj *);
Comp *func_02096630(Comp *, Obj *);
Comp *func_02096810(Comp *, Obj *);
Comp *func_02096b38(Comp *, Obj *);
Comp *func_02096ce0(Comp *, Obj *, s32);
Comp *func_02096d74(Comp *, Obj *, s32);
Comp *func_02098b3c(Comp *, Obj *, s32);
Comp *func_02098dc4(Comp *, Obj *);
Comp *func_020990c0(Comp *, Obj *);
Comp *func_02099334(Comp *, Obj *, s32);
Comp *func_02099420(Comp *, Obj *);
Comp *func_02099880(Comp *, Obj *, s32);
Comp *func_02099af4(Comp *, Obj *, s32);
Comp *func_02099e74(Comp *, Obj *, s32);
Comp *func_0209a650(Comp *, Obj *, s32);
Comp *func_0209a920(Comp *, Obj *);
Comp *func_0209abf4(Comp *, Obj *, s32);
Comp *func_0209ae10(Comp *, Obj *, s32);
}

struct Comp {
    u8 *vt;
    Obj *obj;
    s32 n;
    s32 cur;
    u8 buf[4];
    s32 f14;
    u8 pad18[4];
    u8 f1c;
    u8 pad1d[3];

    void Put(const s32 &i, u8 v) {
        buf[i] = v;
    }
    void Push(u8 v) {
        s32 i;
        for (i = n; i > cur; i--) {
            buf[i] = buf[(u32) (i - 1)];
        }
        Put(cur, v);
        cur++;
        n++;
    }
};

struct Comp3 : Comp {
    u8 *vt2;
    s32 kind;
    s32 pose;
    u8 f2c;
    u8 f2d;

    void InitBase(Obj *o) {
        vt  = data_02133048;
        obj = o;
        n   = 0;
        cur = 0;
        f14 = 0;
        f1c = 1;
    }
    void InitPose(s32 k) {
        vt2  = data_021330ec;
        kind = k;
        pose = func_0208aebc(k)->h[7];
        f2c  = 1;
        f2d  = 0;
    }
    void Init(Obj *o) {
        InitBase(o);
        vt = data_0212f8f8;
        Push(1);
        InitPose(3);
        vt  = data_0212f864;
        vt2 = data_0212f88c;
    }
};

struct Tex {
    u8 body[0x24];
    Tex(s32 k) {
        func_020bd6b8(this, k);
    }
    ~Tex() {
        func_020bd658(this);
    }
};

/* common part of the messages; MsgN is the one sent with type N */
struct MsgHead {
    s16 f0;
    s8 f2;
    s32 f4;
    s32 f8;
    s32 type;
};

struct Msg21 {
    MsgHead head;
    s32 kind;
    Msg21() {
        func_0202c3e0(this);
    }
    ~Msg21() {
        func_02018ac4(this);
    }
};

struct Msg40 {
    MsgHead head;
    Msg40() {
        func_02030430(this);
    }
    ~Msg40() {
        func_02018ac4(this);
    }
};

struct Msg22 {
    MsgHead head;
    Msg22() {
        func_0202e390(this);
    }
    ~Msg22() {
        func_02018ac4(this);
    }
};

struct Msg15 {
    MsgHead head;
    s32 kind;
    Msg15() {
        func_0202a9d8(this);
    }
    ~Msg15() {
        func_02018ac4(this);
    }
};

struct Msg26 {
    MsgHead head;
    Msg26() {
        func_0202c714(this);
    }
    ~Msg26() {
        func_02018ac4(this);
    }
};

struct Msg14 {
    MsgHead head;
    Msg14() {
        func_020293a4(this);
    }
    ~Msg14() {
        func_02018ac4(this);
    }
};

struct Msg36 {
    MsgHead head;
    Msg36() {
        func_0202e668(this);
    }
    ~Msg36() {
        func_02018ac4(this);
    }
};

struct Msg60 {
    MsgHead head;
    Msg60() {
        func_0202bb04(this);
    }
    ~Msg60() {
        func_02018ac4(this);
    }
};

struct Msg72 {
    MsgHead head;
    Msg72() {
        func_020316cc(this);
    }
    ~Msg72() {
        func_02018ac4(this);
    }
};

struct Msg59 {
    MsgHead head;
    s32 kind;
    Msg59() {
        func_020300fc(this);
    }
    ~Msg59() {
        func_02018ac4(this);
    }
};

struct Msg31 {
    MsgHead head;
    Msg31() {
        func_0202c19c(this);
    }
    ~Msg31() {
        func_02018ac4(this);
    }
};

struct Msg25 {
    MsgHead head;
    Msg25() {
        func_0202cba4(this);
    }
    ~Msg25() {
        func_02018ac4(this);
    }
};

struct Msg64 {
    MsgHead head;
    Msg64() {
        func_02030de8(this);
    }
    ~Msg64() {
        func_02018ac4(this);
    }
};

struct Msg57 {
    MsgHead head;
    Msg57() {
        func_0202b75c(this);
    }
    ~Msg57() {
        func_02018ac4(this);
    }
};

struct Msg37 {
    MsgHead head;
    Msg37() {
        func_0202f05c(this);
    }
    ~Msg37() {
        func_02018ac4(this);
    }
};

struct Msg49 {
    MsgHead head;
    u8 kind;
    Msg49() {
        func_02029d30(this);
    }
    ~Msg49() {
        func_02018ac4(this);
    }
};

struct Msg58 {
    MsgHead head;
    Msg58() {
        func_0202b49c(this);
    }
    ~Msg58() {
        func_02018ac4(this);
    }
};

struct Msg67 {
    MsgHead head;
    Msg67() {
        func_0202e0d8(this);
    }
    ~Msg67() {
        func_02018ac4(this);
    }
};

struct Msg65 {
    MsgHead head;
    Msg65() {
        func_020314e4(this);
    }
    ~Msg65() {
        func_02018ac4(this);
    }
};

struct Msg46 {
    MsgHead head;
    Msg46() {
        func_0202da1c(this);
    }
    ~Msg46() {
        func_02018ac4(this);
    }
};

struct Msg53 {
    MsgHead head;
    Msg53() {
        func_0202f65c(this);
    }
    ~Msg53() {
        func_02018ac4(this);
    }
};

struct Msg68 {
    MsgHead head;
    Msg68() {
        func_0202d2a0(this);
    }
    ~Msg68() {
        func_02018ac4(this);
    }
};

struct Msg44 {
    MsgHead head;
    Msg44() {
        func_0202fcd8(this);
    }
    ~Msg44() {
        func_02018ac4(this);
    }
};

struct Msg56 {
    MsgHead head;
    Msg56() {
        func_02031bcc(this);
    }
    ~Msg56() {
        func_02018ac4(this);
    }
};

struct Msg28 {
    MsgHead head;
    Msg28() {
        func_0202be2c(this);
    }
    ~Msg28() {
        func_02018ac4(this);
    }
};

struct Msg66 {
    MsgHead head;
    Msg66() {
        func_02030274(this);
    }
    ~Msg66() {
        func_02018ac4(this);
    }
};

struct Msg10 {
    MsgHead head;
    u8 body[0x18];
    Msg10() {
        func_0201b020(this);
    }
    ~Msg10() {
        func_02018ac4(this);
    }
};

struct Obj {
    void *vt;
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x24 - 0xc];
    Player player;
    u8 pad34[0x78 - 0x34];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    u8 pad9c[0xdc - 0x9c];
    u8 dirty;
    u8 paddd[0x130 - 0xdd];
    Comp *comp;
    u8 pad134[0x144 - 0x134];
    s32 sound;
    u8 pad148[0x14d - 0x148];
    u8 f14d;
    u8 pad14e[0x1a4 - 0x14e];
    Sprite sprite;

    void ApplyScale(const Vec3 &s) {
        if (s != scale) {
            scale.Copy(s);
            dirty = 1;
        }
    }
    void SetScale(const Vec3 &s) {
        ApplyScale(s);
    }
    void SetScale(Fx32 x, Fx32 y, Fx32 z) {
        SetScale(Vec3(x, y, z));
    }
};

static inline u8 *GetModel(u8 *res) {
    u8 *t = res;
    return t + *(s32 *) (t + *(u16 *) (t + 0xe) + 0xc);
}

/* Creates the behaviour object of an actor and sends the messages it starts with, according to its id.
   isNew is 0 when only the page of the object changed (func_02011cdc): some messages are then skipped. */
extern "C" void func_02011dfc(Obj *o, s32 isNew) {
    switch (o->id) {
        case 0x3: {
            Msg21 m;
            m.kind = o->id;
            func_020117d8(o, 21, &m, 0);
            Comp3 *c = (Comp3 *) func_020468a0(0x30, 0, 4);
            if (c != 0) {
                c->Init(o);
            }
            o->comp = c;
            break;
        }
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xa:
        case 0xb: {
            Msg40 m;
            func_020117d8(o, 40, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02099af4(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xc: {
            if (data_0213df5c->f41ec != 0) {
                Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
                if (c != 0) {
                    c = func_0208e7cc(c, o);
                }
                o->comp = c;
            } else {
                o->flags &= ~1;
            }
            break;
        }
        case 0x1b: {
            func_020117d0(o, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_0208dc0c(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x1c: {
            Msg22 m;
            func_020117d8(o, 22, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02095070(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x1d: {
            func_020117d0(o, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02096630(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x1e: {
            if (func_020646f8(data_0213df5c, 0x37) == 0) {
                break;
            }
            func_020117d0(o, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02094ad4(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x1f: {
            o->SetScale(Fx32(0), Fx32(0), Fx32(0));
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02092da0(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16: {
            if (o->id == 19) {
                o->flags |= 0x40000;
                o->SetScale(Fx32(0x1800), Fx32(0x1800), Fx32(0x1800));
            }
            Msg15 m;
            m.kind = o->id - 17;
            func_020117d8(o, 15, &m, 0);
            if (o->id != 22) {
                Comp *c = (Comp *) func_020468a0(0x3c, 0, 4);
                if (c != 0) {
                    c = func_02093f00(c, o, o->id - 17);
                }
                o->comp = c;
            } else {
                Msg26 m2;
                func_020117d8(o, 26, &m2, 0);
                Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
                if (c != 0) {
                    c = func_02090f68(c, o, o->id, 1);
                }
                o->comp = c;
            }
            func_020f08a8(GetModel(o->sprite.res), 0, 0x1f0000);
            break;
        }
        case 0x18: {
            s32 idx = func_02083a14(&data_0213df5c->book);
            if (idx != data_0213df5c->f4800 || func_020839e8(&data_0213df5c->book) == 0) {
                o->flags |= 0x82;
                break;
            }
            Tex t(0xffff);
            func_020bd43c(&t, data_02117a2c[idx], 32, 32, 4);
            func_020bba14(&o->sprite, &t);
            Comp *c = (Comp *) func_020468a0(0x24, 0, 4);
            if (c != 0) {
                c = func_0208d658(c, o, o->id - 23);
            }
            o->comp = c;
            func_020117d0(o, 0);
            o->f14d = 1;
            break;
        }
        case 0x28: {
            func_02011090(o, 40, 1, 1, 0);
            o->sound = func_020d516c(0x269, &o->pos);
            break;
        }
        case 0x37: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_0208eed8(c, o);
            }
            o->comp = c;
            func_0208ed24(c, data_0213df5c->f44bd);
            func_020117d0(o, 0);
            break;
        }
        case 0x38: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02094734(c, o);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x2f: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_020963ec(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x39: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209436c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x3a: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209436c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x3b: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x64, 0, 4);
            if (c != 0) {
                c = func_0208e45c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x3c: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209436c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x3d: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x64, 0, 4);
            if (c != 0) {
                c = func_0208e45c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x3e: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02096d74(c, o, o->id);
            }
            o->comp = c;
            Msg36 m;
            func_020117d8(o, 36, &m, 0);
            break;
        }
        case 0x3f: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02099880(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x40: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209436c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x41: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x64, 0, 4);
            if (c != 0) {
                c = func_0208e45c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x42: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x64, 0, 4);
            if (c != 0) {
                c = func_0208e45c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x43: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x64, 0, 4);
            if (c != 0) {
                c = func_0208e45c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x44: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02099880(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x45: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02096d74(c, o, o->id);
            }
            o->comp = c;
            Msg36 m;
            func_020117d8(o, 36, &m, 0);
            break;
        }
        case 0x46: {
            o->flags &= ~0x10000000;
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209436c(c, o, o->id);
            }
            o->comp = c;
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            break;
        }
        case 0x17: {
            o->flags |= 0x400;
            Comp *c = (Comp *) func_020468a0(0x24, 0, 4);
            if (c != 0) {
                c = func_0208d658(c, o, o->id - 23);
            }
            o->comp = c;
            func_020117d0(o, 0);
            break;
        }
        case 0x19:
        case 0x1a: {
            Comp *c = (Comp *) func_020468a0(0x24, 0, 4);
            if (c != 0) {
                c = func_0208d658(c, o, o->id - 23);
            }
            o->comp = c;
            o->f14d = 1;
            func_020117d0(o, 0);
            break;
        }
        case 0x21: {
            Msg60 m;
            void *h = func_020117d8(o, 60, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_020906cc(c, o);
            }
            o->comp = c;
            Msg72 m2;
            func_020117d8(o, 72, &m2, h);
            func_02011090(o, 39, 0, 1, 0);
            break;
        }
        case 0x22:
        case 0x2c: {
            o->comp = 0;
            func_02011090(o, 0, 1, 1, 0);
            break;
        }
        case 0x23: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_0209254c(c, o);
            }
            o->comp = c;
            func_02011090(o, 0, 0, 1, 0);
            break;
        }
        case 0x24: {
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02096ce0(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0x25: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02096810(c, o);
            }
            o->comp = c;
            func_02011090(o, 0, 1, 1, 0);
            func_02011090(o, 200, 1, 1, 0);
            o->sound = func_020d516c(0x269, &o->pos);
            break;
        }
        case 0x27: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_0208ea08(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x26: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_0208ec44(c, o);
            }
            o->comp = c;
            break;
        }
        case 0xe: {
            Msg59 m;
            m.kind = 39;
            func_020117d8(o, 59, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02099420(c, o);
            }
            o->comp = c;
            break;
        }
        case 0xf: {
            Msg59 m;
            m.kind = 34;
            func_020117d8(o, 59, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02099420(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x35: {
            func_02011090(o, 200, 1, 1, 0);
            break;
        }
        case 0x36: {
            func_02011090(o, 200, 1, 1, 0);
            break;
        }
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5a:
        case 0x5b: {
            Msg31 m;
            func_020117d8(o, 31, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02092850(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_02117940[o->id - 83], 64, 64, 4);
            func_020bba14(&o->sprite, &t);
            func_02011090(o, 0, 0, 1, 0);
            break;
        }
        case 0x6a:
        case 0x6b:
        case 0x6c:
        case 0x6d:
        case 0x6e:
        case 0x6f:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x73: {
            Msg14 m;
            if (isNew != 0) {
                func_020117d8(o, 14, &m, 0);
            }
            Comp *c = (Comp *) func_020468a0(0x64, 0, 4);
            if (c != 0) {
                c = func_0208e45c(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_021179a0[o->id - 106], 32, 32, 4);
            func_020bba14(&o->sprite, &t);
            break;
        }
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7a:
        case 0x7b:
        case 0x7c:
        case 0x7d:
        case 0x7e:
        case 0x7f: {
            Msg14 m;
            if (isNew != 0) {
                func_020117d8(o, 14, &m, 0);
            }
            Comp *c = (Comp *) func_020468a0(0x64, 0, 4);
            if (c != 0) {
                c = func_0208e45c(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_021179a0[o->id - 106], 64, 64, 4);
            func_020bba14(&o->sprite, &t);
            break;
        }
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x84:
        case 0x85:
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
        case 0x8a:
        case 0x8b:
        case 0x8c:
        case 0x8d:
        case 0x8e:
        case 0x8f: {
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209436c(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_02117980[o->id - 128], 64, 64, 4);
            func_020bba14(&o->sprite, &t);
            break;
        }
        case 0x90:
        case 0x91:
        case 0x92:
        case 0x93:
        case 0x94: {
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209436c(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_02117934[o->id - 144], 64, 64, 4);
            func_020bba14(&o->sprite, &t);
            break;
        }
        case 0x95: {
            Msg14 m;
            func_020117d8(o, 14, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209436c(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0x96:
        case 0x97:
        case 0x98:
        case 0x99:
        case 0x9a:
        case 0x9b:
        case 0x9c:
        case 0x9d:
        case 0x9e:
        case 0x9f: {
            Msg25 m;
            func_020117d8(o, 25, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02090ce4(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_02117954[o->id - 150], 64, 64, 4);
            func_020bba14(&o->sprite, &t);
            break;
        }
        case 0x5c:
        case 0x5f:
        case 0x60:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x66: {
            Msg26 m;
            void *h = func_020117d8(o, 26, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02090f68(c, o, o->id, 0);
            }
            o->comp = c;
            switch (o->id) {
                case 96:
                    func_02011090(o, 0, 1, 1, 0);
                    break;
                case 178:
                    func_02011090(o, 200, 1, 1, 0);
                    break;
                case 102: {
                    Msg72 m2;
                    func_020117d8(o, 72, &m2, h);
                    func_02011090(o, 39, 0, 1, 0);
                    break;
                }
            }
            break;
        }
        case 0x68: {
            Msg64 m;
            func_020117d8(o, 64, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209a650(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, 0x2039, 32, 64, 4);
            func_020bd42c(&t, 0x400);
            func_020bba14(&o->sprite, &t);
            func_020bb824(&o->sprite, 1, func_02044580(0x1a32), 0x200, 0, 0);
            break;
        }
        case 0x61: {
            Msg26 m;
            func_020117d8(o, 26, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02090f68(c, o, o->id, 0);
            }
            o->comp = c;
            func_02011090(o, 0, 1, 1, 0);
            break;
        }
        case 0x5d: {
            Msg57 m;
            func_020117d8(o, 57, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208f110(c, o, o->id);
            }
            o->comp = c;
            func_02011090(o, 0, 1, 1, 0);
            break;
        }
        case 0x67: {
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208f9c8(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x5e:
        case 0x65:
        case 0xa0:
        case 0xa2: {
            Msg26 m;
            func_020117d8(o, 26, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02090f68(c, o, o->id, 1);
            }
            o->comp = c;
            if (o->id == 101) {
                func_02011090(o, 0, 1, 1, 0);
                func_02011090(o, 200, 1, 1, 0);
            }
            break;
        }
        case 0xa3: {
            Msg26 m;
            func_020117d8(o, 26, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02090f68(c, o, o->id, 1);
            }
            o->comp = c;
            if ((data_0213df5c->flags & 0x20) != 0) {
                o->comp->f1c = 0;
            }
            break;
        }
        case 0xe9:
        case 0xea:
        case 0xeb:
        case 0xec:
        case 0xed:
        case 0xee:
        case 0xef:
        case 0xf0:
        case 0xf1:
        case 0xf2:
        case 0xf3:
        case 0xf4: {
            Msg36 m;
            func_020117d8(o, 36, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02096d74(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_02117968[o->id - 233], 32, 32, 4);
            func_020bba14(&o->sprite, &t);
            break;
        }
        case 0xb9:
        case 0xba:
        case 0xbb:
        case 0xbc:
        case 0xbd:
        case 0xbe:
        case 0xbf:
        case 0xc0:
        case 0xc1:
        case 0xc2:
        case 0xc3:
        case 0xc4:
        case 0xc5:
        case 0xc6:
        case 0xc7:
        case 0xc8:
        case 0xc9:
        case 0xca:
        case 0xcb:
        case 0xcc:
        case 0xcd:
        case 0xce:
        case 0xcf:
        case 0xd0: {
            Msg37 m;
            if (isNew != 0) {
                func_020117d8(o, 37, &m, 0);
            }
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02098b3c(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_021179cc[o->id - 185], 32, 32, 4);
            func_020bba14(&o->sprite, &t);
            break;
        }
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
        case 0xd8:
        case 0xd9:
        case 0xda:
        case 0xdb:
        case 0xdc:
        case 0xdd:
        case 0xde:
        case 0xdf:
        case 0xe0:
        case 0xe1:
        case 0xe2:
        case 0xe3:
        case 0xe4:
        case 0xe5:
        case 0xe6:
        case 0xe7:
        case 0xe8: {
            Msg14 m;
            if (isNew != 0) {
                func_020117d8(o, 14, &m, 0);
            }
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02099880(c, o, o->id);
            }
            o->comp = c;
            Tex t(0xffff);
            func_020bd43c(&t, data_021179fc[o->id - 209], 32, 32, 4);
            func_020bba14(&o->sprite, &t);
            break;
        }
        case 0xa4: {
            Msg49 m;
            m.kind = func_0204cbc0(0, 10);
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xa5: {
            Msg49 m;
            m.kind = 0;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xaa: {
            Msg49 m;
            m.kind = 5;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xab: {
            Msg49 m;
            m.kind = 6;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xa6: {
            Msg49 m;
            m.kind = 1;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xa7: {
            Msg49 m;
            m.kind = 3;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xa8: {
            Msg49 m;
            m.kind = 4;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xa9: {
            Msg49 m;
            m.kind = 2;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xac: {
            Msg49 m;
            m.kind = 7;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xad: {
            Msg49 m;
            m.kind = 8;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xae: {
            Msg49 m;
            m.kind = 0;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xaf: {
            Msg49 m;
            m.kind = 0;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xb0: {
            Msg49 m;
            m.kind = 0;
            func_020117d8(o, 49, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208e014(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xb1: {
            Msg58 m;
            func_020117d8(o, 58, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0208f4a8(c, o, o->id);
            }
            o->comp = c;
            func_02011090(o, 39, 1, 1, 0);
            break;
        }
        case 0xb2: {
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02090bec(c, o, o->id);
            }
            o->comp = c;
            func_02011090(o, 200, 1, 1, 0);
            break;
        }
        case 0xa1: {
            Msg67 m;
            func_020117d8(o, 67, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x30, 0, 4);
            if (c != 0) {
                c = func_02094d48(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xb7: {
            Msg65 m;
            func_020117d8(o, 65, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02099e74(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0x69: {
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209abf4(c, o, o->id);
            }
            o->comp = c;
            func_02011090(o, 0, 1, 1, 0);
            break;
        }
        case 0xb3:
        case 0xb6: {
            Msg46 m;
            func_020117d8(o, 46, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209491c(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xb4: {
            Msg53 m;
            func_020117d8(o, 53, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_020990c0(c, o);
            }
            o->comp = c;
            break;
        }
        case 0xf5: {
            Msg68 m;
            func_020117d8(o, 68, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_020938f8(c, o);
            }
            o->comp = c;
            break;
        }
        case 0xb5: {
            Msg44 m;
            func_020117d8(o, 44, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_02099334(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0xb8: {
            Msg56 m;
            func_020117d8(o, 56, &m, 0);
            Comp *c = (Comp *) func_020468a0(0x5c, 0, 4);
            if (c != 0) {
                c = func_0209ae10(c, o, o->id);
            }
            o->comp = c;
            break;
        }
        case 0x104: {
            Msg28 m;
            func_020117d8(o, 28, &m, 0);
            break;
        }
        case 0x105: {
            Msg66 m;
            func_020117d8(o, 66, &m, 0);
            Msg28 m2;
            func_020117d8(o, 28, &m2, 0);
            func_0200b9d0(&o->player, 0, -1);
            Track *k = func_0200b8ac(&o->player);
            k->speed = Fx32(0x2000);
            k->f14   = 0;
            k->f16   = 0x40;
            o->flags |= 0x100;
            break;
        }
        case 0x14a: {
            Msg10 m;
            func_020117d8(o, 10, &m, 0);
            break;
        }
        case 0x4: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_0209a920(c, o);
            }
            o->comp = c;
            func_020117d0(o, 0);
            break;
        }
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x4b: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02098dc4(c, o);
            }
            o->comp = c;
            func_02011090(o, 0, 1, 1, 0);
            func_020117d0(o, 0);
            break;
        }
        case 0x5:
        case 0x128: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_02096b38(c, o);
            }
            o->comp = c;
            break;
        }
        case 0x2: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_020916f8(c, o);
            }
            o->comp = c;
            func_020117d0(o, 0);
            func_020f08a8(GetModel(o->sprite.res), 0, 0x1f0000);
            break;
        }
        case 0xfd: {
            Comp *c = (Comp *) func_020468a0(0x30, 0, 4);
            if (c != 0) {
                c = func_0208f834(c, o, o->id);
            }
            o->comp = c;
            func_020117d0(o, 0);
            break;
        }
        case 0x101: {
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_0209308c(c, o);
            }
            o->comp = c;
            func_020117d0(o, 0);
            break;
        }
        case 0x112:
        case 0x11c:
        case 0x11d:
        case 0x11e: {
            o->flags |= 0x400;
            break;
        }
        case 0x10e:
        case 0x10f:
        case 0x110:
        case 0x111:
        case 0x113:
        case 0x114:
        case 0x11a:
        case 0x11b: {
            o->comp = 0;
            break;
        }
        case 0x2a: {
            func_02011090(o, 39, 0, 1, 0);
            Comp *c = (Comp *) func_020468a0(0x20, 0, 4);
            if (c != 0) {
                c = func_0209125c(c, o);
            }
            o->comp = c;
            break;
        }
    }
}
