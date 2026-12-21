/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

struct Spr {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x130 - 0xc];
    s32 f130;
};

struct Obj : VA {
    Spr *spr;
    u8 pad8[8];
    u8 keys[16];
};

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

extern "C" {
void func_0205871c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_0208b754(Obj *, s32);
u8 *func_0208afd0(s32);
void func_02083dc8(u8 *, s32);
extern s32 data_02139fa4;
extern u8 *data_0213e434;

s32 func_0208b4fc(Obj *o, s32 arg1) {
    u8 *g;
    s32 *p;
    s32 cost;
    s32 cur;
    s32 d;

    if (o->keys[arg1] != 0x5E) {
        return func_0208b754(o, arg1);
    }
    cost = *(s16 *) (func_0208afd0(o->spr->id) + 0xE) * 2;
    g    = data_0213e434;
    if (*(s32 *) (g + 0x2F60) < cost) {
        func_0205871c(data_02139fa4, 0x139, -1, 0, 0, 1);
        return 0;
    }
    if (*(s32 *) (g + 0x215C) >= 6) {
        func_0205871c(data_02139fa4, 0x98B, -1, 0, 0, 1);
        return 0;
    }
    o->spr->flags |= 0x82;
    o->spr->flags &= ~1;
    func_02083dc8(data_0213e434 + 0x18, o->spr->id);
    data_0213e434[0x44D1] = 1;
    ((Money *) (data_0213e434 + 0x2F60))->Add(-cost);
    o->spr->f130 = 0;
    if (o != 0) {
        o->f1();
    }
    return 0;
}
}
