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

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x1a4 - 0xe0];
    u8 sprite[4];
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    Actor *actor;
    u8 pad20[0x30 - 0x20];
    u16 anim;
    u8 rest[0x3c - 0x32];
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    u16 f1c;
    u8 pad1e[0x24 - 0x1e];
    s32 f24;
    s32 f28;
    u8 pad2c[4];
    u16 f30;
    u8 rest[0x4c - 0x32];
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 rest[0x30 - 0x1c];
};

struct Msg1b {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    Actor *actor;
    u8 pad20[0x2f - 0x20];
    u8 f2f;
    u8 rest[0x34 - 0x30];
};

struct Msg21 {
    u8 base[0x10];
    Actor *actor;
    u16 id;
    s32 arg;
};

struct Msg26 {
    u8 base[0x10];
    s32 val;
    u8 rest[0x1c - 0x14];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 snd;
    u8 pad14[4];
    Vec3 pos;
    u8 pad24[4];
};

struct Cell {
    s32 w[9];
};

struct Self {
    void *vt;
    Actor *actor;
    u8 pad8[0x28 - 8];
    u8 on;
    u8 busy;
    u8 pad2a[2];
    s32 sound;
    u8 frame;
    u8 idx;
    u8 pad32[2];
    s32 timer;
};

extern "C" {
extern s32 data_0211dd74[];
extern u16 *data_02130e30[];
extern u8 data_0211dd64[];

void func_0201d10c(Msg03 *);
void func_02027708(Msg21 *);
void func_020269fc(Msg08 *);
void func_02019ccc(Msg10 *);
void func_0201c9f0(Msg1b *);
void func_02026c30(Msg26 *);
void func_02028774(Msg2d *);
void func_02018880(void *, s32, void *, s32);
void func_020117e8(void *, s32, void *, void *);
void func_02018ac4(void *);
s32 func_020d516c(s32, const Vec3 *);
void func_020d50f0(s32);
void func_020bd6b8(Cell *, s32);
void func_020bd43c(Cell *, u32, s32, s32, s32);
void func_020bba14(void *, Cell *);
void func_020bd658(Cell *);

s32 func_0203045c(Self *o, s32 msg, Actor *who) {
    switch (msg) {
        case 10: {
            Msg26 m26;
            Msg03 m03;
            func_02026c30(&m26);
            m26.val = 0;
            func_020117e8(who, 0x26, &m26, o);
            func_0201d10c(&m03);
            m03.anim  = 0xd5;
            m03.actor = o->actor;
            func_02018880(who->queue, 3, &m03, 0);
            func_02018ac4(&m03);
            func_02018ac4(&m26);
            return 0;
        }
        case 0x4e:
            *(u8 *) who = o->on;
            return 0;
        case 0x53: {
            Cell c;
            o->on   = 0;
            o->busy = 0;
            if (o->sound != 0) {
                func_020d50f0(o->sound);
                o->sound = 0;
            }
            o->frame = 0;
            func_020bd6b8(&c, 0xffff);
            func_020bd43c(&c, 0x2039, 0x20, 0x20, 4);
            func_020bba14(o->actor->sprite, &c);
            func_020bd658(&c);
            return 0;
        }
        case 0x52: {
            Cell c;
            o->busy = 1;
            if (o->sound != 0) {
                func_020d50f0(o->sound);
                o->sound = 0;
            }
            o->sound = func_020d516c(data_0211dd74[o->idx], &o->actor->pos);
            o->frame = 0;
            func_020bd6b8(&c, 0xffff);
            func_020bd43c(&c, data_02130e30[o->idx][o->frame], 0x20, 0x20, 4);
            func_020bba14(o->actor->sprite, &c);
            o->timer = data_0211dd64[o->idx];
            func_020bd658(&c);
            return 0;
        }
        case 0x59: {
            Cell c;
            o->idx++;
            if (o->idx >= 5) {
                o->idx = 0;
            }
            o->frame = 0;
            func_020bd6b8(&c, 0xffff);
            func_020bd43c(&c, data_02130e30[o->idx][o->frame], 0x20, 0x20, 4);
            func_020bba14(o->actor->sprite, &c);
            if (o->sound != 0) {
                func_020d50f0(o->sound);
                o->sound = 0;
            }
            o->sound = func_020d516c(data_0211dd74[o->idx], &o->actor->pos);
            o->timer = data_0211dd64[o->idx];
            func_020bd658(&c);
            return 0;
        }
        case 0x4f: {
            Msg1b m1b;
            Msg21 m21;
            Msg2d m2d;
            Msg03 m03;
            Msg10 m10;
            o->on = 1;
            func_0201c9f0(&m1b);
            m1b.f2f   = 1;
            m1b.actor = o->actor;
            func_02027708(&m21);
            m21.actor = o->actor;
            m21.id    = 0x52;
            func_02028774(&m2d);
            m2d.snd = 0xbf;
            m2d.pos = o->actor->pos;
            func_0201d10c(&m03);
            m03.anim = 0x1a;
            func_020117e8(who, 3, &m03, 0);
            func_020117e8(who, 0x21, &m21, 0);
            func_020117e8(who, 0x2d, &m2d, 0);
            m03.anim = 0x18;
            func_020117e8(who, 3, &m03, 0);
            func_02019ccc(&m10);
            m10.pos = o->actor->pos;
            func_020117e8(who, 0x10, &m10, 0);
            func_020117e8(who, 0x1b, &m1b, 0);
            func_02018ac4(&m10);
            func_02018ac4(&m03);
            func_02018ac4(&m2d);
            func_02018ac4(&m21);
            func_02018ac4(&m1b);
            return 0;
        }
        case 0x50: {
            Msg1b m1b;
            Msg21 m21;
            Msg2d m2d;
            Msg03 m03;
            Msg10 m10;
            o->on = 0;
            func_0201c9f0(&m1b);
            m1b.f2f   = 1;
            m1b.actor = o->actor;
            func_02027708(&m21);
            m21.actor = o->actor;
            m21.id    = 0x53;
            func_02028774(&m2d);
            m2d.snd = 0xbf;
            m2d.pos = o->actor->pos;
            func_0201d10c(&m03);
            m03.anim = 0x1a;
            func_020117e8(who, 3, &m03, 0);
            func_020117e8(who, 0x21, &m21, 0);
            func_020117e8(who, 0x2d, &m2d, 0);
            m03.anim = 0x18;
            func_020117e8(who, 3, &m03, 0);
            func_02019ccc(&m10);
            m10.pos = o->actor->pos;
            func_020117e8(who, 0x10, &m10, 0);
            func_020117e8(who, 0x1b, &m1b, 0);
            func_02018ac4(&m10);
            func_02018ac4(&m03);
            func_02018ac4(&m2d);
            func_02018ac4(&m21);
            func_02018ac4(&m1b);
            return 0;
        }
        case 0x51: {
            Msg26 m26;
            Msg1b m1b;
            Msg03 m03;
            Msg10 m10;
            Msg08 m08;
            func_02026c30(&m26);
            m26.val = 0;
            func_020117e8(o->actor, 0x26, &m26, o);
            func_0201c9f0(&m1b);
            m1b.f2f   = 1;
            m1b.actor = o->actor;
            func_020269fc(&m08);
            m08.f1c = 0;
            m08.f28 = 0;
            m08.f30 = 0x91;
            m08.f24 = 5;
            func_0201d10c(&m03);
            m03.anim = 0x92;
            func_020117e8(who, 3, &m03, 0);
            func_020117e8(who, 8, &m08, 0);
            m03.anim = 0x90;
            func_020117e8(who, 3, &m03, 0);
            func_02019ccc(&m10);
            m10.pos = o->actor->pos;
            func_020117e8(who, 0x10, &m10, 0);
            func_020117e8(who, 0x1b, &m1b, 0);
            func_02018ac4(&m10);
            func_02018ac4(&m03);
            func_02018ac4(&m08);
            func_02018ac4(&m1b);
            func_02018ac4(&m26);
            return 0;
        }
    }
    return 0;
}
}
