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

struct Sim {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x128 - 0xe0];
    u8 events[4];
};

struct World {
    u8 pad[0xf8];
    Sim *sim;
};

struct Spot {
    u8 pad[4];
    Vec3 pos;
};

struct Handler {
    void *vt;
    Sim *obj;
    s32 n;
    s32 cur;
    u8 buf[1];
};

struct MsgAnim {
    u8 base[0x20];
    Sim *target;
    u8 pad24[0x30 - 0x24];
    u16 anim;
    u8 b32;
    u8 b33;
    u8 rest[0x3c - 0x34];
};

struct MsgStop {
    u8 base[0x10];
    s32 f10;
    u8 rest[0x1c - 0x14];
};

struct MsgFace {
    u8 base[0x10];
    Vec3 pos;
    u16 mode;
    u8 rest[0x30 - 0x1e];
};

struct MsgMove {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 rest[0x34 - 0x28];
};

struct MsgWait {
    u8 base[0x1c];
    u16 time;
    Fx32 speed;
    u8 pad24[8];
    s32 f2c;
    u16 anim;
    u8 pad32[6];
    u8 b38;
    u8 rest[0x48 - 0x39];
};

extern "C" {
extern World *data_0213e440;
extern s32 data_027e0000;

void func_0201d0ac(MsgAnim *);
void func_02026b70(MsgStop *);
void func_02019cdc(MsgFace *);
void func_0202693c(MsgWait *);
void func_0201c990(MsgMove *);
void func_0208b31c(Handler *);
void func_0208b2e0(Handler *);
void func_0208b264(Handler *);
void func_0200fb30(Sim *, s32, s32);
void func_020117e8(Sim *, s32, void *, s32);
Spot *func_02014eac(Sim *, Vec3 *);
void func_02018acc(void *);
s32 func_01ffaf60(void *, s32, s32);
void func_02018af8(void *, s32, s32, s32);

s32 func_020922b4(Handler *h, s32 idx) {
    switch (h->buf[idx]) {
        case 0x1b: {
            Sim *sim = data_0213e440->sim;
            MsgAnim anim;
            MsgStop stop;
            MsgFace face;
            MsgMove move;
            MsgWait wait;
            s32 i;

            func_0201d0ac(&anim);
            func_02026b70(&stop);
            func_02019cdc(&face);
            func_0202693c(&wait);
            func_0201c990(&move);
            func_0208b31c(h);
            for (i = h->n; i > h->cur; i--) {
                h->buf[i] = h->buf[(u32) (i - 1)];
            }
            h->buf[h->cur] = 0xc;
            h->cur++;
            h->n++;
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_0200fb30(sim, 0, 0);
            stop.f10 = 0;
            func_020117e8(sim, 0x26, &stop, 0);
            anim.target = h->obj;
            anim.b33    = 1;
            anim.anim   = 0;
            func_020117e8(sim, 3, &anim, 0);
            wait.anim  = 0x70;
            wait.time  = 0x1fe;
            wait.f2c   = 0;
            wait.speed = Fx32(0x800);
            wait.b38   = 1;
            func_020117e8(sim, 8, &wait, 0);
            anim.target = h->obj;
            anim.anim   = 0x29;
            anim.b33    = 1;
            func_020117e8(sim, 3, &anim, 0);
            anim.anim   = 0x6f;
            anim.target = 0;
            anim.b33    = 0;
            func_020117e8(sim, 3, &anim, 0);
            face.pos  = h->obj->pos;
            face.mode = 7;
            func_020117e8(sim, 0x10, &face, 0);
            move.pos   = func_02014eac(h->obj, &sim->pos)->pos;
            move.speed = Fx32(0x1000);
            func_020117e8(sim, 0x1b, &move, 0);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_02018acc(&move);
            func_02018acc(&wait);
            func_02018acc(&face);
            func_02018acc(&stop);
            func_02018acc(&anim);
            return 5;
        }
        case 0xc:
            if (func_01ffaf60(data_0213e440->sim->queue, 8, 0) == 0) {
                return 0;
            }
            func_0208b2e0(h);
            func_02018af8(data_0213e440->sim->events, 2, 0, 2);
            func_0208b264(h);
            return 6;
        default:
            return 0;
    }
}
}
