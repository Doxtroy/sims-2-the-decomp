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
    u8 log[0x215c - 0x18];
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
extern Game *data_0213e434;
extern World *data_0213e580;
extern s32 data_02139fa4;
extern s32 data_027e0000;
extern SimList data_027e0014[];

s32 func_0208b148(Handler *, s32);
void func_02083dc8(void *, s32);
s32 func_02083d1c(void *, u32);
void func_0208b3d4(Handler *, s32);
void func_0201d124(MsgAnim *);
void func_0202873c(MsgTalk *);
void func_02019cdc(MsgFace *);
void func_020117e8(Sim *, s32, void *, s32);
void func_02018acc(void *);
void func_02048108(s32, s32, s32, Sim *, s32, s32);
void func_02018af8(void *, s32, Sim *, s32);
void func_0206466c(Game *, s32, s32);
void func_020d5680(s32, Vec3 *);
SimNode *func_0204561c(SimList *);

s32 func_020900b8(Handler *h, s32 idx) {
    switch (h->buf[idx]) {
        case 3:
            return func_0208b148(h, idx);
        case 0x5a:
            if (data_0213e434->count < 6) {
                if (h->f1d == 0) {
                    if (h->f1e == 0) {
                        func_02083dc8(data_0213e434->log, 0x145);
                    } else {
                        func_02083dc8(data_0213e434->log, 0x147);
                    }
                } else {
                    if (h->f1e == 0) {
                        func_02083dc8(data_0213e434->log, 0x146);
                    } else {
                        func_02083dc8(data_0213e434->log, 0x148);
                    }
                }
                func_0208b3d4(h, 0x5a);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                MsgAnim anim;
                MsgTalk talk;
                MsgFace face;
                func_0201d124(&anim);
                func_0202873c(&talk);
                talk.kind = 0x266;
                anim.f10  = 0x47;
                anim.anim = 0x15;
                func_020117e8(data_0213e580->sim, 0x2d, &talk, 0);
                func_020117e8(data_0213e580->sim, 3, &anim, 0);
                func_02019cdc(&face);
                face.pos = h->obj->pos;
                func_020117e8(data_0213e580->sim, 0x10, &face, 0);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                func_02018acc(&face);
                func_02018acc(&talk);
                func_02018acc(&anim);
            }
            return 4;
        case 5:
            func_02048108(data_02139fa4, 0xd, 1, h->obj, 0, 0);
            return 0;
        case 0x59:
            h->f1d = 1;
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_02018af8(h->obj->events, 0x4a, data_0213e580->sim, 2);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            return 6;
        case 0x1d:
            if (data_0213e434->count < 6 && func_02083d1c(data_0213e434->log, 0x4d) == 6) {
                func_02083dc8(data_0213e434->log, 0x4d);
                func_0206466c(data_0213e434, 0x25, 0);
                func_0208b3d4(h, 0x1d);
                func_020d5680(0x47, &h->obj->pos);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                for (SimNode *node = func_0204561c(&data_027e0014[data_027e0000]); node != 0; node = node->next) {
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
                func_0208b3d4(h, 0x1d);
            }
            return 4;
        default:
            return 0;
    }
}
}
