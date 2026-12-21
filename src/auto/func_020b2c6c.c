/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;

typedef struct {
    u8 frame;
    u8 timer;
    u8 id;
    u8 active;
} Anim;

typedef struct {
    void *f0;
    Anim a[3];
    u8 f10;
} G;

typedef struct {
    u8 p0[4];
    u32 f4;
} O;

typedef struct {
    u8 p0[0x24];
    O **objs;
} P;

extern G *data_0213e70c;
extern s32 data_027e0000;
extern u16 data_02125fd4[][5];
extern S16 data_02125f94[];

void func_020b0700(void *, s32);
void func_0203de9c(S16, u16, u16, s32, s32, s32, s32, A16, B8, s32);
void func_0203d15c(s32, S16);

void func_020b2c6c(P *p) {
    s32 i;
    Anim *a;
    A16 ha;
    B8 hb;
    u8 *pb;
    u16 *pa;
    u8 t;
    u8 f;
    s32 fl;

    for (i = 0; i < 3; i++) {
        a = &data_0213e70c->a[i];
        if (a->active != 0) {
            a->timer--;
            if (a->timer == 0) {
                a->timer = 1;
                a->frame++;
                if (a->frame >= 5) {
                    a->frame  = 0;
                    a->active = 0;
                    p->objs[(u32) (i + 6)]->f4 &= ~1;
                    if (data_027e0000 == 0) {
                        data_027e0000 = 1;
                    } else {
                        data_027e0000 = 0;
                    }
                    func_020b0700(data_0213e70c->f0, i);
                    if (data_027e0000 == 0) {
                        data_027e0000 = 1;
                    } else {
                        data_027e0000 = 0;
                    }
                }
                f = a->frame;
                if (i == 2) {
                    fl = 0x200;
                } else {
                    fl = 0;
                }
                pb    = (u8 *) &hb;
                pb[0] = 0;
                pb[1] = 0;
                pb[2] = 0;
                pb[3] = 0;
                ha.a  = 0;
                ha.b  = 0;
                func_0203de9c(data_02125f94[data_0213e70c->f10], data_02125fd4[i][f], 1, 0, 0, 0, 0, ha, hb, fl | 1);
                func_0203d15c(i, data_02125f94[data_0213e70c->f10]);
                t                      = data_0213e70c->a[i].id;
                data_0213e70c->a[i].id = data_0213e70c->f10;
                data_0213e70c->f10     = t;
            }
        }
    }
}
