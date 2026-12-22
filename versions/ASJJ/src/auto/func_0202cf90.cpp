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
void func_02018ac4(void *);
void func_02018af0(void *, s32, void *, s32);
void func_02027708(void *);
void func_0204811c(s32, s32, s32, s32, Ent *, s32);
s32 func_0204cbc0(s32, s32);
s32 func_020d516c(s32, void *);
extern s32 data_02139a84;
extern u8 *data_0213df5c;

s32 func_0202cf90(Obj *o, s32 msg, s32 arg) {
    switch (msg) {
        case 10:
            o->target = (Ent *) arg;
            func_02018af0(o->target->queue, 0x54, o->ent, 2);
            return 0;
        case 47:
            ((Money *) (data_0213df5c + 0x2f68))->Add(-1);
            func_0204811c(data_02139a84, 0x11, 1, 0, o->ent, 0);
            func_020d516c(0x15C, o->ent->pos);
            return 2;
        case 48:
            return 0;
        case 49: {
            Msg m;
            func_02027708(&m);
            m.ent  = o->target;
            m.kind = 2;
            func_020117e8(o->ent, 0x21, &m, 0);
            o->ok = arg;
            if (o->ok == 1) {
                ((Money *) (data_0213df5c + 0x2f68))->Add(func_0204cbc0(1, 0x14));
                func_020d516c(0x172, o->ent->pos);
            }
            func_0204811c(data_02139a84, 0xC, 1, 0, 0, 0);
            func_02018ac4(&m);
            return 2;
        }
    }
    return 0;
}
}
