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
    u8 pad0[0x21e4];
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

extern Pad *data_0213996c;
extern s32 data_02139a84;
extern Touch *data_0213d43c;
extern Game *data_0213df5c;
extern Engine *data_0213e0a8;
extern u8 data_ov004_0214a224[];
extern u8 data_ov004_0214a22c[];
extern u8 data_ov004_0214a234[];

void func_ov004_02149774(O *, s32 *);
void func_020d54a8(s32);
void func_0204811c(s32, s32, s32, s32, s32, s32);
s32 func_02077ec0(Rec *, s32);
s32 func_0207354c(u8 *, s32);
s32 func_020646f8(Game *, s32);
void func_0207f1ac(Rec *, s32, s32);
void func_02095a80(void *, Sim *);
void func_0208259c(s32 *, Rec *);
void func_020d940c(Dt *, s32 *);
u8 *func_020524a8(s32);
void func_02050acc(u8 *, s32);

void func_ov004_021499dc(O *o) {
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
        func_ov004_02149774(o, &h);
    }
    if (data_0213996c->trig & 1) {
        func_020d54a8(0x160);
        o->over->flags |= 1;
        o->back->flags &= ~1;
        func_0204811c(data_02139a84, 0xc, 1, 0, 0, 0);
        return;
    }
    if (!data_0213d43c->touching) {
        return;
    }
    x = data_0213d43c->x;
    y = data_0213d43c->y;
    if (x > 0xd5 && x < 0xf5 && y > 0x9a && y < 0xba) {
        func_020d54a8(0x160);
        o->over->flags |= 1;
        o->back->flags &= ~1;
        func_0204811c(data_02139a84, 0xc, 1, 0, 0, 0);
        return;
    }
    for (i = 0; i < 5; i++) {
        if ((x > 0x2d && x < 0xa5) || (x > 4 && x < 0x34)) {
            if ((y > data_ov004_0214a234[i] && y < data_ov004_0214a234[i] + 0x10) ||
                (y > data_ov004_0214a224[i] - 0x10 && y < data_ov004_0214a224[i] + 0x10)) {
                if (o->mode == 0) {
                    id = data_ov004_0214a22c[i];
                    if (func_02077ec0(data_0213df5c->recs, id) != 0 && func_0207354c(data_0213df5c->grp, id) != 0 &&
                        (func_020646f8(data_0213df5c, 0x15) != 0 || id != 0x14)) {
                        func_020d54a8(0x159);
                        func_0207f1ac(data_0213df5c->recs, (u8) o->sim->idx, data_ov004_0214a22c[(u32) i]);
                        func_02095a80(o->sim->f130, o->sim);
                        func_0208259c(&t, &data_0213df5c->recs[o->sim->idx]);
                        func_020d940c(&d, &t);
                        func_02050acc(func_020524a8((u8) d.wd + 0x80), 1);
                        simIdx   = o->sim->idx;
                        m.s.c    = simIdx;
                        m.s.w    = 0x58;
                        m.s.f0   = 0;
                        m.s.type = simIdx + 0xa7;
                        m.s.a    = 0;
                        m.s.b    = 0;
                        m.s.f1   = 0;
                        m.s.f2   = 0;
                        func_0204811c(data_02139a84, 0xe, 1, data_0213e0a8->fF8, m.w[0], m.w[1]);
                        return;
                    }
                } else {
                    id = data_ov004_0214a22c[i];
                    if (func_0207354c(data_0213df5c->grp, id) != 0 &&
                        (id != 0x14 || func_020646f8(data_0213df5c, 0x15) != 0)) {
                        func_020d54a8(0x159);
                        func_0204811c(data_02139a84, 0x2c, 1, data_ov004_0214a22c[(u32) i], 0, 0);
                        return;
                    }
                }
                func_020d54a8(0x160);
            }
        }
    }
}
