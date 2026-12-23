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

struct Handler;

struct Sim {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pade[0x78 - 0xe];
    Vec3 pos;
    u8 pad84[0x128 - 0x84];
    u8 events[8];
    Handler *handler;
};

struct Handler {
    void *vt;
    Sim *obj;
    s32 n;
    s32 cur;
    u8 buf[13];
    u8 f1d;
    u8 f1e;

    void Clear() {
        n   = 0;
        cur = 0;
    }
    void Insert(u8 action) {
        for (s32 i = n; i > cur; i--) {
            buf[i] = buf[(u32) (i - 1)];
        }
        buf[cur] = action;
        cur++;
        n++;
    }
};

struct World {
    u8 pad[0xf8];
    Sim *sim;
};

struct Game {
    u8 pad0[0x18];
    u8 log[0x2164 - 0x18];
    s32 count;
};

struct SimNode {
    Sim *sim;
    SimNode *next;
};

struct SimList {
    u8 pad[0x34];
};

struct MsgAnim {
    u8 base[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    u16 anim;
    u8 rest[0x3c - 0x32];
};

struct MsgTalk {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 rest[0x28 - 0x14];
};

struct MsgFace {
    u8 base[0x10];
    Vec3 pos;
    u8 rest[0x30 - 0x1c];
};

extern "C" {
extern Game *data_0213df5c;
extern World *data_0213e0a8;
extern s32 data_02139a84;
extern s32 data_027e0000;
extern SimList data_027e0014[];

s32 func_0208b034(Handler *, s32);
void func_02083c90(void *, s32);
s32 func_02083be4(void *, u32);
void func_0208b2c0(Handler *, s32);
void func_0201d10c(MsgAnim *);
void func_02028774(MsgTalk *);
void func_02019ccc(MsgFace *);
void func_020117e8(Sim *, s32, void *, s32);
void func_02018ac4(void *);
void func_0204811c(s32, s32, s32, Sim *, s32, s32);
void func_02018af0(void *, s32, Sim *, s32);
void func_02064720(Game *, s32, s32);
void func_020d516c(s32, Vec3 *);
SimNode *func_02045630(SimList *);

s32 func_0208ff90(Handler *h, s32 idx) {
    switch (h->buf[idx]) {
        case 3:
            return func_0208b034(h, idx);
        case 0x5a:
            if (data_0213df5c->count < 6) {
                if (h->f1d == 0) {
                    if (h->f1e == 0) {
                        func_02083c90(data_0213df5c->log, 0x145);
                    } else {
                        func_02083c90(data_0213df5c->log, 0x147);
                    }
                } else {
                    if (h->f1e == 0) {
                        func_02083c90(data_0213df5c->log, 0x146);
                    } else {
                        func_02083c90(data_0213df5c->log, 0x148);
                    }
                }
                func_0208b2c0(h, 0x5a);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                MsgAnim anim;
                MsgTalk talk;
                MsgFace face;
                func_0201d10c(&anim);
                func_02028774(&talk);
                talk.kind = 0x266;
                anim.f10  = 0x47;
                anim.anim = 0x15;
                func_020117e8(data_0213e0a8->sim, 0x2d, &talk, 0);
                func_020117e8(data_0213e0a8->sim, 3, &anim, 0);
                func_02019ccc(&face);
                face.pos = h->obj->pos;
                func_020117e8(data_0213e0a8->sim, 0x10, &face, 0);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                func_02018ac4(&face);
                func_02018ac4(&talk);
                func_02018ac4(&anim);
            }
            return 4;
        case 5:
            func_0204811c(data_02139a84, 0xd, 1, h->obj, 0, 0);
            return 0;
        case 0x59:
            h->f1d = 1;
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_02018af0(h->obj->events, 0x4a, data_0213e0a8->sim, 2);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            return 6;
        case 0x1d:
            if (data_0213df5c->count < 6 && func_02083be4(data_0213df5c->log, 0x4d) == 6) {
                func_02083c90(data_0213df5c->log, 0x4d);
                func_02064720(data_0213df5c, 0x25, 0);
                func_0208b2c0(h, 0x1d);
                func_020d516c(0x47, &h->obj->pos);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                for (SimNode *node = func_02045630(&data_027e0014[data_027e0000]); node != 0; node = node->next) {
                    Sim *sim = node->sim;
                    if (sim->type == 2 && sim->id == 0x35) {
                        sim->handler->Clear();
                        sim->handler->Insert(5);
                    }
                }
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
            } else {
                func_0208b2c0(h, 0x1d);
            }
            return 4;
        default:
            return 0;
    }
}
}
