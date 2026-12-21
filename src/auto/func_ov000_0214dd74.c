/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct {
    u16 x;
    u16 y;
} Pt;

typedef struct {
    u8 flags;
    u8 pad[0x29];
    Pt p;
} Touch;

typedef struct {
    u8 pad[4];
    s32 mode;
} Scene;

typedef struct {
    u8 pad[0xda8];
    Scene *scene;
} Game;

typedef struct {
    u8 pad[0xf8];
    u8 *obj;
} Snd;

typedef struct {
    u8 pad[6];
    u16 keys;
} Pad;

typedef struct {
    s32 money;
    s32 earned;
    s32 spent;
    u8 flag;
} Money;

typedef struct {
    u8 *model;
    void *pal;
    s32 f8;
    u16 t;
    u8 id;
    u8 pad;
} Ent;

typedef struct {
    u8 pad0[0x24];
    s32 **x24;
    Ent ent[3];
    u8 pad58[0xc9ec - 0x58];
    s32 c9ec;
    s32 c9f0;
    u8 c9f4;
    u8 c9f5;
    u8 c9f6;
    u8 c9f7;
    u8 padc9f8[0xc9fd - 0xc9f8];
    u8 c9fd[2];
    u8 padc9ff;
    u8 ca00;
    u8 padca01[0xca0e - 0xca01];
    u8 ca0e;
    u8 ca0f;
    u8 ca10;
} Obj;

extern Pad *data_02139e8c;
extern Game *data_02139fa4;
extern Snd *data_0213e580;
extern Touch *data_0213d95c;
extern u8 *data_0213e434;
extern u8 data_ov000_0214e9bc[];

void func_02018af8(u8 *, s32, s32, s32);
void func_02048108(Game *, s32, s32, s32, s32, s32);
void func_ov000_0214d3d0(Obj *);
void func_ov000_0214cc30(Obj *);
void func_ov000_0214c6cc(Obj *);
void func_ov000_0214c398(Obj *);
void func_0204eef0(u16, u16);
void func_ov000_0214c000(Obj *);
void func_ov000_0214bb4c(Obj *);
void func_ov000_0214ba40(Obj *);
void func_020165bc(s32, s32);
void func_ov000_0214b978(Obj *);
void func_0204ef3c(s32, s32);
s32 func_0204f700(Touch *, Pt, void *, s32, s32 *);
void func_ov000_0214a2a0(Obj *, s32, s32);
void func_020d59bc(s32);

void func_ov000_0214dd74(Obj *o) {
    Scene *sc;
    s32 mode;
    u8 *snd;
    u8 v;
    s32 t;
    s32 i;
    s32 all;
    s32 j;
    Ent *e;
    Money *m;
    s32 d;
    u8 *g;
    Touch *tp;
    s32 sel;
    Pt p;

    if (data_02139e8c->keys & 0xa) {
        sc = data_02139fa4->scene;
        if (sc != 0) {
            mode = sc->mode;
        } else {
            mode = 0x32;
        }
        if (mode == 2) {
            snd = data_0213e580->obj;
            if (snd != 0) {
                func_02018af8(snd + 0x128, 2, 0, 2);
            }
            func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
        } else {
            func_02048108(data_02139fa4, 0x18, 0, 0, 0, 0);
            func_02048108(data_02139fa4, 0, 1, 0, 0, 0);
        }
    }
    o->ca00 = 0;
    switch (o->c9f4) {
        case 0:
            func_ov000_0214d3d0(o);
            break;
        case 1:
            func_ov000_0214cc30(o);
            break;
        case 2:
            func_ov000_0214c6cc(o);
            break;
        case 3:
            func_ov000_0214c398(o);
            break;
        case 4:
            if (o->ca10 == 0) {
                o->c9f4 = 5;
            } else {
                o->ca10 -= 2;
                t = o->ca10 >> 5;
                func_0204eef0(t + 12, 4 - t);
            }
            break;
        case 5:
            func_ov000_0214c000(o);
            break;
        case 6:
            func_ov000_0214bb4c(o);
            break;
    }
    func_ov000_0214ba40(o);
    for (i = 0; i < 2; i++) {
        u8 *b = (u8 *) o + i;
        u8 v  = b[0xc9fd];
        u8 *q = b + 0xc9fd;
        if (v != 0) {
            *q = v - 1;
            if (*q == 0) {
                func_020165bc((*o->x24)[(u32) (i + 3)], 0);
            }
        }
    }
    func_ov000_0214b978(o);
    if (o->c9f4 <= 2 && (((u32) (data_0213d95c->flags << 29)) >> 31) == 0) {
        all = 1;
        for (j = 0; j < 3; j++) {
            if (o->ent[j].id != 5 && o->ent[j].t < 0xa00) {
                all = 0;
            }
        }
        if (all == 1) {
            if (o->c9f6 == 0) {
                o->c9f4 = 3;
                o->c9f5 = 0;
                o->c9f0 = 5000;
                o->ca0e = 0x14;
                o->ca0f = 0x80;
                func_0204ef3c(2, 0x1c);
                func_0204eef0(0x10, 0);
            } else {
                d = o->c9ec;
                g = data_0213e434;
                *(s32 *) (g + 0x2f60) += d;
                m = (Money *) (g + 0x2f60);
                if (*(s32 *) (g + 0x2f60) > 999999) {
                    m->money = 999999;
                } else if (*(s32 *) (g + 0x2f60) < 0) {
                    m->money = 0;
                }
                if (d > 0) {
                    m->flag = 1;
                    m->earned += d;
                    if (m->earned > 999999 || m->earned < 0) {
                        m->earned = 999999;
                    }
                } else {
                    m->spent -= d;
                    if (m->spent > 999999 || m->spent < 0) {
                        m->spent = 999999;
                    }
                }
                sc = data_02139fa4->scene;
                if (sc != 0) {
                    mode = sc->mode;
                } else {
                    mode = 0x32;
                }
                if (mode == 2) {
                    snd = data_0213e580->obj;
                    if (snd != 0) {
                        func_02018af8(snd + 0x128, 2, 0, 2);
                    }
                    func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
                } else {
                    func_02048108(data_02139fa4, 5, 1, 0, 0, 0);
                }
            }
        }
    }
    if (o->ca00 != 0) {
        return;
    }
    tp = data_0213d95c;
    if ((((u32) (tp->flags << 27)) >> 31) == 0) {
        return;
    }
    p.x = tp->p.x;
    p.y = tp->p.y;
    if (func_0204f700(tp, p, data_ov000_0214e9bc, 3, &sel) == 0) {
        return;
    }
    func_ov000_0214a2a0(o, o->c9f7 + 5, 0);
    o->c9f7 = sel;
    func_ov000_0214a2a0(o, o->c9f7 + 5, 1);
    func_020d59bc(0x161);
    if (o->c9f4 <= 2) {
        o->c9f4 = o->c9f7;
        o->c9f5 = 0;
    }
}
