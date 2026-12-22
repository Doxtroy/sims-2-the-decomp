/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_0204cb3c(s32 lo, s32 hi);
void func_020d5544(s32 id, u8 *pos);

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

extern Keys *data_02139d4c;
extern Obj *data_0213e590;

void func_0209eca4(void) {
    Obj *o;

    data_0213e590->pos += data_0213e590->vel;
    if (data_0213e590->pos < 0) {
        data_0213e590->pos = 0;
        data_0213e590->vel *= -1;
        func_020d5544(0x21, data_0213e590->f94 + 0x78);
    } else if (data_0213e590->pos > 0x70) {
        data_0213e590->pos = 0x70;
        data_0213e590->vel *= -1;
        func_020d5544(0x21, data_0213e590->f94 + 0x78);
    }
    if (data_0213e590->f98 == 0) {
        if (data_02139d4c->trg & 0x20) {
            data_0213e590->vel -= 2;
            if (data_0213e590->vel < -12) {
                data_0213e590->vel = -12;
            }
        }
        if (data_02139d4c->trg & 0x10) {
            data_0213e590->vel += 2;
            if (data_0213e590->vel > 12) {
                data_0213e590->vel = 12;
            }
        }
        if ((data_02139d4c->trg & 2) && data_0213e590->f92 != 0) {
            data_0213e590->f92 = 0;
            data_0213e590->f91 = -2;
            o                  = data_0213e590;
            o->f90             = func_0204cb3c(-2, 2) + o->vel / 4;
        }
    } else {
        if (data_0213e590->target < data_0213e590->pos + data_0213e590->vel) {
            data_0213e590->vel -= 2;
            if (data_0213e590->vel < -12) {
                data_0213e590->vel = -12;
            }
        } else if (data_0213e590->target > data_0213e590->pos + data_0213e590->vel) {
            data_0213e590->vel += 2;
            if (data_0213e590->vel > 12) {
                data_0213e590->vel = 12;
            }
        }
        if (data_0213e590->f92 != 0) {
            data_0213e590->f92 = 0;
            data_0213e590->f91 = -2;
            o                  = data_0213e590;
            o->f90             = func_0204cb3c(-2, 2) + o->vel / 4;
        }
    }
    if (data_0213e590->vel > 0) {
        data_0213e590->vel--;
    }
    if (data_0213e590->vel < 0) {
        data_0213e590->vel++;
    }
}
