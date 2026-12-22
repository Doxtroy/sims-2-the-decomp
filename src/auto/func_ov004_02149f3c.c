/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 type;
    u8 a;
    u8 b;
    u16 w;
    u8 c;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} MsgS;
typedef union {
    MsgS s;
    s32 w[2];
} Msg;

typedef struct {
    s32 a, b, c, wd;
} Dt;

typedef struct {
    u8 pad0[6];
    u16 trig;
} Pad;

typedef struct {
    u8 b0 : 4;
    u8 touching : 1;
    u8 b5 : 3;
    u8 pad1[0x29];
    u16 x;
    u16 y;
} Touch;

typedef struct {
    u8 raw[0x2c];
} Rec;

typedef struct {
    u8 pad0[0x21dc];
    Rec recs[1];
    u8 pad1[0x41f8 - 0x21dc - 0x2c];
    u8 grp[1];
} Game;

typedef struct {
    s32 f0;
    u32 flags;
} Spr;

typedef struct {
    u8 pad0[0xa];
    u16 idx;
    u8 padC[0x124];
    void *f130;
} Sim;

typedef struct {
    u8 pad0[0xf8];
    s32 fF8;
} Engine;

typedef struct {
    u8 pad0[0x24];
    u8 dirty;
    u8 f25;
    u8 mode;
    u8 f27;
    Sim *sim;
    Spr *over;
    Spr *back;
} O;

extern Pad *data_02139e8c;
extern s32 data_02139fa4;
extern Touch *data_0213d95c;
extern Game *data_0213e434;
extern Engine *data_0213e580;
extern u8 data_ov004_0214a798[];
extern u8 data_ov004_0214a7a0[];
extern u8 data_ov004_0214a7a8[];

void func_ov004_02149c54(O *, s32 *);
void func_020d59bc(s32);
void func_02048108(s32, s32, s32, s32, s32, s32);
s32 func_02077ef4(Rec *, s32);
s32 func_0207355c(u8 *, s32);
s32 func_02064644(Game *, s32);
void func_0207f2e8(Rec *, s32, s32);
void func_02095c94(void *, Sim *);
void func_020826e4(s32 *, Rec *);
void func_020d9920(Dt *, s32 *);
u8 *func_02052258(s32);
void func_02050af0(u8 *, s32);

void func_ov004_02149f3c(O *o) {
    s32 h;
    s32 t;
    Msg m;
    Dt d;
    u8 i;
    u16 x;
    u16 y;
    u8 id;
    u16 simIdx;

    h = 1;
    if (o->dirty != 0) {
        func_ov004_02149c54(o, &h);
    }
    if (data_02139e8c->trig & 1) {
        func_020d59bc(0x160);
        o->over->flags |= 1;
        o->back->flags &= ~1;
        func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
        return;
    }
    if (!data_0213d95c->touching) {
        return;
    }
    x = data_0213d95c->x;
    y = data_0213d95c->y;
    if (x > 0xd5 && x < 0xf5 && y > 0x9a && y < 0xba) {
        func_020d59bc(0x160);
        o->over->flags |= 1;
        o->back->flags &= ~1;
        func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
        return;
    }
    for (i = 0; i < 5; i++) {
        if ((x > 0x2d && x < 0xa5) || (x > 4 && x < 0x34)) {
            if ((y > data_ov004_0214a7a8[i] && y < data_ov004_0214a7a8[i] + 0x10) ||
                (y > data_ov004_0214a798[i] - 0x10 && y < data_ov004_0214a798[i] + 0x10)) {
                if (o->mode == 0) {
                    id = data_ov004_0214a7a0[i];
                    if (func_02077ef4(data_0213e434->recs, id) != 0 && func_0207355c(data_0213e434->grp, id) != 0 &&
                        (func_02064644(data_0213e434, 0x15) != 0 || id != 0x14)) {
                        func_020d59bc(0x159);
                        func_0207f2e8(data_0213e434->recs, (u8) o->sim->idx, data_ov004_0214a7a0[(u32) i]);
                        func_02095c94(o->sim->f130, o->sim);
                        func_020826e4(&t, &data_0213e434->recs[o->sim->idx]);
                        func_020d9920(&d, &t);
                        func_02050af0(func_02052258((u8) d.wd + 0x80), 1);
                        simIdx   = o->sim->idx;
                        m.s.c    = simIdx;
                        m.s.w    = 0x58;
                        m.s.f0   = 0;
                        m.s.type = simIdx + 0xa7;
                        m.s.a    = 0;
                        m.s.b    = 0;
                        m.s.f1   = 0;
                        m.s.f2   = 0;
                        func_02048108(data_02139fa4, 0xe, 1, data_0213e580->fF8, m.w[0], m.w[1]);
                        return;
                    }
                } else {
                    id = data_ov004_0214a7a0[i];
                    if (func_0207355c(data_0213e434->grp, id) != 0 &&
                        (id != 0x14 || func_02064644(data_0213e434, 0x15) != 0)) {
                        func_020d59bc(0x159);
                        func_02048108(data_02139fa4, 0x2c, 1, data_ov004_0214a7a0[(u32) i], 0, 0);
                        return;
                    }
                }
                func_020d59bc(0x160);
            }
        }
    }
}
