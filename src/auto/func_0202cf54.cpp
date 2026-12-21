/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

struct Ent {
    u8 pad0[0x78];
    u8 pos[0xB0];
    u8 queue[4];
};

struct Msg {
    u8 pad0[0x10];
    Ent *ent;
    s16 kind;
    u8 pad16[6];
};

struct Obj {
    void *vt;
    Ent *ent;
    u8 pad8[0x20];
    Ent *target;
    u8 ok;
};

extern "C" {
void func_020117e8(Ent *, s32, void *, s32);
void func_02018acc(void *);
void func_02018af8(void *, s32, void *, s32);
void func_020276c8(void *);
void func_02048108(s32, s32, s32, s32, Ent *, s32);
s32 func_0204cbb4(s32, s32);
s32 func_020d5680(s32, void *);
extern s32 data_02139fa4;
extern u8 *data_0213e434;

s32 func_0202cf54(Obj *o, s32 msg, s32 arg) {
    switch (msg) {
        case 10:
            o->target = (Ent *) arg;
            func_02018af8(o->target->queue, 0x54, o->ent, 2);
            return 0;
        case 47:
            ((Money *) (data_0213e434 + 0x2F60))->Add(-1);
            func_02048108(data_02139fa4, 0x11, 1, 0, o->ent, 0);
            func_020d5680(0x15C, o->ent->pos);
            return 2;
        case 48:
            return 0;
        case 49: {
            Msg m;
            func_020276c8(&m);
            m.ent  = o->target;
            m.kind = 2;
            func_020117e8(o->ent, 0x21, &m, 0);
            o->ok = arg;
            if (o->ok == 1) {
                ((Money *) (data_0213e434 + 0x2F60))->Add(func_0204cbb4(1, 0x14));
                func_020d5680(0x172, o->ent->pos);
            }
            func_02048108(data_02139fa4, 0xC, 1, 0, 0, 0);
            func_02018acc(&m);
            return 2;
        }
    }
    return 0;
}
}
