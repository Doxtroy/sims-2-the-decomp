/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_0204cbc0(s32 lo, s32 hi);
void func_020d516c(s32 id, u8 *pos);

typedef struct {
    u8 pad0[0x88];
    s16 pos;
    s8 vel;
    u8 pad8b;
    s16 target;
    u8 pad8e[2];
    s8 f90;
    s8 f91;
    u8 f92;
    u8 pad93;
    u8 *f94;
    u8 f98;
} Obj;

typedef struct {
    u16 cur;
    u16 trg;
} Keys;

extern Keys *data_0213996c;
extern Obj *data_0213e1f8;

void func_0209eb7c(void) {
    Obj *o;

    data_0213e1f8->pos += data_0213e1f8->vel;
    if (data_0213e1f8->pos < 0) {
        data_0213e1f8->pos = 0;
        data_0213e1f8->vel *= -1;
        func_020d516c(0x21, data_0213e1f8->f94 + 0x78);
    } else if (data_0213e1f8->pos > 0x70) {
        data_0213e1f8->pos = 0x70;
        data_0213e1f8->vel *= -1;
        func_020d516c(0x21, data_0213e1f8->f94 + 0x78);
    }
    if (data_0213e1f8->f98 == 0) {
        if (data_0213996c->trg & 0x20) {
            data_0213e1f8->vel -= 2;
            if (data_0213e1f8->vel < -12) {
                data_0213e1f8->vel = -12;
            }
        }
        if (data_0213996c->trg & 0x10) {
            data_0213e1f8->vel += 2;
            if (data_0213e1f8->vel > 12) {
                data_0213e1f8->vel = 12;
            }
        }
        if ((data_0213996c->trg & 2) && data_0213e1f8->f92 != 0) {
            data_0213e1f8->f92 = 0;
            data_0213e1f8->f91 = -2;
            o                  = data_0213e1f8;
            o->f90             = func_0204cbc0(-2, 2) + o->vel / 4;
        }
    } else {
        if (data_0213e1f8->target < data_0213e1f8->pos + data_0213e1f8->vel) {
            data_0213e1f8->vel -= 2;
            if (data_0213e1f8->vel < -12) {
                data_0213e1f8->vel = -12;
            }
        } else if (data_0213e1f8->target > data_0213e1f8->pos + data_0213e1f8->vel) {
            data_0213e1f8->vel += 2;
            if (data_0213e1f8->vel > 12) {
                data_0213e1f8->vel = 12;
            }
        }
        if (data_0213e1f8->f92 != 0) {
            data_0213e1f8->f92 = 0;
            data_0213e1f8->f91 = -2;
            o                  = data_0213e1f8;
            o->f90             = func_0204cbc0(-2, 2) + o->vel / 4;
        }
    }
    if (data_0213e1f8->vel > 0) {
        data_0213e1f8->vel--;
    }
    if (data_0213e1f8->vel < 0) {
        data_0213e1f8->vel++;
    }
}
