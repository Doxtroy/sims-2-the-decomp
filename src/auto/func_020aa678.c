/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a, b, c;
} S12;

typedef struct {
    u16 x, y;
} Pt;

typedef struct {
    u8 op;
    u8 arg;
} Cmd;

typedef struct {
    u16 cnt;
    u8 b2;
    u8 b3[2];
    u8 b5;
    s8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
    u8 pe[0x20];
} Snd;

typedef struct {
    u16 held;
    u16 prev;
    u16 press;
    u16 release;
    Pt pt;
    u8 touch;
    u8 pad;
} Keys;

typedef struct {
    u8 p0[0x14];
    u8 *p14;
    u8 p18[0xa];
    u16 f22;
    u8 p24[6];
    u8 b2a;
    u8 p2b[2];
    u8 b2d;
    u8 b2e;
} G;

typedef struct {
    u8 p0[8];
    s32 kind;
    u8 pc[0x8bc - 0xc];
    s32 tick;
    s32 p8c0;
    Keys irq;
    Keys main;
    Snd cur;
    Snd saved;
    u32 *bits;
    u8 p940[0x94c - 0x940];
    Cmd *text;
    Cmd *textCur;
    Cmd *draw;
    Cmd *drawCur;
    Cmd cmds[0x20];
    G *trk;
    u8 p9a0[8];
    u8 **tbl;
    u8 p9ac[0xa40 - 0x9ac];
    u32 fa40;
    u32 fa44;
    u32 fa48;
    u16 textLen;
    u16 drawLen;
    u8 pa50[2];
    u8 flags;
    u8 pa53;
    u8 fa54;
    u8 mode;
    u8 key;
    u8 pa57[0xa6c - 0xa57];
    u8 flags2;
} Obj;

extern s32 data_0213d95c;
extern u8 data_0212564c[];

void func_020a89ac(Obj *, Keys *);
void func_02046384(void *, s32, s32);
void func_020d0a80(void);
void func_020a9278(Snd *);
void func_020d5f80(S12 *);
void func_020d5cb8(S12);
void func_020d5f2c(S12 *, s32, s32, s32, s32);
void func_020aaab8(Obj *, s32, s32);
void func_020a9788(Cmd *, Snd *);
void func_020a999c(Cmd *, Snd *, u8 **, u8);
void func_020aa030(Obj *, s32);
void func_020a9d30(Obj *);
s32 func_0204f700(s32, Pt, void *, s32, u32 *);

void func_020aa678(Obj *o, s32 tick) {
    S12 stop;
    S12 play;
    u32 sel;
    s32 type;
    s32 val;

    o->flags |= 8;
    o->fa54 = o->trk->b2e - o->trk->b2a;
    o->tick = 2500 / o->trk->b2d;
    if (!(o->flags2 & 8)) {
        func_020a89ac(o, &o->irq);
    } else {
        func_02046384(&o->irq, 0, sizeof(Keys));
    }
    if (tick != 0) {
        o->trk->f22++;
        o->cur.cnt--;
        if (o->cur.cnt == 0) {
            if ((o->flags & 0x10) && o->kind != 1) {
                o->trk->p14 = o->tbl[o->cur.bd * 2];
            } else {
                o->trk->p14 = o->tbl[4];
            }
            o->cur.cnt = *o->trk->p14 + 1;
            o->trk->p14++;
        }
    }
    if (o->flags2 & 4) {
        func_020d0a80();
        o->flags2 &= ~4;
    }
    if ((o->flags & 0x40) && tick != 0) {
        func_020a9278(&o->cur);
        if (o->cur.ba < 13) {
            val  = o->cur.ba * o->cur.ba * 0x2c + 0x200;
            type = 3;
        } else if (o->cur.ba > 13) {
            val  = (o->cur.ba - 12) * 100;
            type = 4;
        } else {
            func_020d5f80(&stop);
            func_020d5cb8(stop);
            goto done;
        }
        func_020d5f2c(&play, type, 0x8000, val, o->cur.bb + 1);
        func_020d5cb8(play);
    done:
        o->flags &= ~0x40;
    }
    if ((o->mode == 1 || (o->mode == 10 && (o->flags & 0x10))) && (o->textLen != 0 || o->drawLen != 0)) {
        o->fa48 = -1;
        if (o->drawCur >= o->draw + o->drawLen) {
            func_020aaab8(o, 10, 0);
        } else {
            func_020a9788(o->drawCur, &o->cur);
            while ((o->drawCur++)->op != 10) {
            }
        }
        if (tick == 0) {
            return;
        }
        if (o->textCur == 0) {
            return;
        }
        if (o->textCur >= o->text + o->textLen) {
            func_020aaab8(o, 10, 0);
            return;
        }
        func_020a999c(o->textCur, &o->cur, o->tbl, (o->flags & 0x10) ? 1 : 0);
        while ((o->textCur++)->op != 10) {
        }
        return;
    }
    if (o->flags2 & 8) {
        o->fa40 = 0;
        o->fa44 = 0;
        o->fa48 = 0;
        return;
    }
    o->fa48 |= o->fa44;
    o->fa44 = 0;
    if (o->kind != 1) {
        func_020aa030(o, tick);
        if (tick != 0) {
            func_020a999c(o->cmds, &o->cur, o->tbl, (o->flags & 0x10) ? 1 : 0);
        }
    }
    func_020a9d30(o);
    if (o->irq.touch & 1) {
        if (func_0204f700(data_0213d95c, o->irq.pt, data_0212564c, 0x27, &sel) != 0) {
            o->key = sel;
        } else {
            o->key = 0x27;
        }
    } else {
        o->key = 0x27;
    }
}
