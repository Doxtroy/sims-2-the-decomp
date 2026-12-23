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
};

struct Ctl {
    virtual ~Ctl();
};

struct Obj130 {
    u8 pad0[8];
    s32 f8;
    s32 fc;
};

struct Anim {
    u8 pad0[4];
    s32 f4;
    u8 pad1[2];
    u16 kind;
    u8 pad2[0x130 - 0xc];
    Ctl *ctl;
};

struct Actor {
    u8 pad0[0x1c];
    Anim *f1c;
    u8 pad1[0x78 - 0x20];
    s32 pos[3];
    u8 pad2[0x128 - 0x84];
    u8 f128[8];
    Obj130 *f130;
    Actor *f134;
    u8 pad3[0x1f8 - 0x138];
    u16 done : 1;
    u16 rest : 15;
    u8 pad4[0x1fe - 0x1fa];
    u16 anim;
};

struct Self {
    void *vt;
    Actor *owner;
    u8 pad0[0x28 - 8];
    Actor *f28;
    u8 pad1[0x31 - 0x2c];
    u8 f31;
    u8 f32;
    u8 f33;
};

struct Game {
    s32 flags;
    u8 pad0[0x3c - 4];
    s32 f3c;
    u8 pad1[0x2158 - 0x40];
    u8 f2158;
    u8 pad2[0x2170 - 0x2159];
    Fx32 f2170;
    u8 pad3[0x21d9 - 0x2174];
    u8 f21d9;
    u8 pad4[0x259c - 0x21da];
    Actor *f259c;
    u8 pad5[0x4620 - 0x25a0];
    u8 f4620[0x480c - 0x4620];
    s32 f480c;
};

struct World {
    u8 pad0[0xf4];
    s32 mode;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 pressed;
};

extern "C" {
extern Game *data_0213e2f4;
extern World *data_0213e440;
extern Pad *data_02139d4c;

void func_020326d4(Actor *, s32, s32);
void func_02031ec8(Actor *, s32);
Actor *func_02086da0(World *, Actor *, s32, s32, Fx32, s32, s32);
u8 func_02063e30(void *, s32);
s32 func_020645cc(Game *, s32);
void func_020645f4(Game *, s32, s32);
void func_02095be4(Obj130 *, Actor *);
void func_02018af8(void *, s32, Actor *, s32);
void func_02011090(Actor *, s32, s32, s32, s32);
s32 func_0200aac4(Actor *, s32);
s32 func_0204c9f8(s32);
s32 func_0209b2b8(World *, s32);
s32 func_0209b318(World *, s32, s32);
s32 func_0209b024(s32, s32 *);

void func_020332f8(Self *o) {
    bool enough = true;
    bool below  = false;
    if (data_0213e2f4->f480c < data_0213e2f4->f3c) {
        enough = false;
        below  = true;
    }

    if (o->f31 != 0) {
        func_020326d4(o->owner, enough, below);
    } else {
        func_02031ec8(o->owner, 1);
    }
    if (o->owner->f134 != NULL) {
        o->owner->f134->f134 = 0;
        o->owner->f134       = 0;
    }
    o->f28 = func_02086da0(data_0213e440, o->owner, -1, -1, 0x384000, -1, 1);
    if (func_02063e30(data_0213e2f4->f4620, data_0213e440->mode) != 0) {
        if (func_02086da0(data_0213e440, o->owner, 0xb, 0x104, 0x64000, -1, 1) != NULL) {
            data_0213e2f4->f2170 = Fx32(-0x1000);
            data_0213e2f4->f21d9 = 1;
        }
    }
    if (data_0213e440->mode == 6 && func_020645cc(data_0213e2f4, 0x33) != 0 && func_020645cc(data_0213e2f4, 0x34) == 0 &&
        func_02063e30(data_0213e2f4->f4620, 6) == 0) {
        func_020645f4(data_0213e2f4, 0x34, 1);
        Actor *a = data_0213e2f4->f259c;
        if (a != NULL) {
            Obj130 *p = a->f130;
            p->f8     = 0;
            p->fc     = 0;
            func_02095be4(p, a);
        }
    }
    if (o->f28 != NULL && o->f32 == 0) {
        func_02018af8(o->f28->f128, 3, o->owner, 2);
    }
    Anim *an = o->owner->f1c;
    if (an != NULL && an->kind != 0x103 && an->kind != 0xff && an->kind != 0xfe && an->kind != 0xfa) {
        an->f4 |= 0x82;
        if (o->owner->f1c->ctl != NULL) {
            delete o->owner->f1c->ctl;
            o->owner->f1c->ctl = 0;
        }
        o->owner->f1c = 0;
    }
    if (data_0213e2f4->flags & 0x80) {
        return;
    }
    if (data_02139d4c->pressed & 2) {
        data_0213e2f4->f2158 = !data_0213e2f4->f2158;
    }
    if (data_02139d4c->held & 0xf0) {
        if (below) {
            func_02011090(o->owner, 0x6a, 1, 0, 0);
        } else if (data_0213e2f4->f2158 == 0) {
            func_02011090(o->owner, func_0200aac4(o->owner, 0), 1, 0, 0);
        } else {
            func_02011090(o->owner, func_0200aac4(o->owner, 5), 1, 0, 0);
        }
        o->f33 = func_0204c9f8(6) + 6;
        return;
    }
    bool found = false;
    s32 n      = func_0209b2b8(data_0213e440, 0xd);
    if (n > 0) {
        for (u8 i = 0; i < n; i++) {
            if (func_0209b024(func_0209b318(data_0213e440, 0xd, i), o->owner->pos) != 0) {
                func_02011090(o->owner, 0xac, 1, 0, 0);
                found = true;
                break;
            }
        }
    }
    if (found) {
        return;
    }
    if (o->owner->anim != 0 && o->owner->anim != 1) {
        s32 k = 1;
        if (o->owner->anim != 0) {
            o->f33--;
            if (o->f33 == 0) {
                o->f33 = func_0204c9f8(6) + 6;
                k      = 2;
            }
        }
        func_02011090(o->owner, func_0200aac4(o->owner, k), 1, 0, 0);
    } else if (o->owner->anim == 1 && o->owner->done == 1) {
        func_02011090(o->owner, func_0200aac4(o->owner, 1), 1, 0, 0);
    }
}
}
