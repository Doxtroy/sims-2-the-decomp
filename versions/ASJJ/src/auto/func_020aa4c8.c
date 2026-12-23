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

extern s32 data_0213d43c;
extern u8 data_02125178[];

void func_020a87fc(Obj *, Keys *);
void func_02046398(void *, s32, s32);
void func_020d056c(void);
void func_020a90c8(Snd *);
void func_020d5a6c(S12 *);
void func_020d57a4(S12);
void func_020d5a18(S12 *, s32, s32, s32, s32);
void func_020aa908(Obj *, s32, s32);
void func_020a95d8(Cmd *, Snd *);
void func_020a97ec(Cmd *, Snd *, u8 **, u8);
void func_020a9e80(Obj *, s32);
void func_020a9b80(Obj *);
s32 func_0204f69c(s32, Pt, void *, s32, u32 *);

void func_020aa4c8(Obj *o, s32 tick) {
    S12 stop;
    S12 play;
    u32 sel;
    s32 type;
    s32 val;

    o->flags |= 8;
    o->fa54 = o->trk->b2e - o->trk->b2a;
    o->tick = 2500 / o->trk->b2d;
    if (!(o->flags2 & 8)) {
        func_020a87fc(o, &o->irq);
    } else {
        func_02046398(&o->irq, 0, sizeof(Keys));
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
        func_020d056c();
        o->flags2 &= ~4;
    }
    if ((o->flags & 0x40) && tick != 0) {
        func_020a90c8(&o->cur);
        if (o->cur.ba < 13) {
            val  = o->cur.ba * o->cur.ba * 0x2c + 0x200;
            type = 3;
        } else if (o->cur.ba > 13) {
            val  = (o->cur.ba - 12) * 100;
            type = 4;
        } else {
            func_020d5a6c(&stop);
            func_020d57a4(stop);
            goto done;
        }
        func_020d5a18(&play, type, 0x8000, val, o->cur.bb + 1);
        func_020d57a4(play);
    done:
        o->flags &= ~0x40;
    }
    if ((o->mode == 1 || (o->mode == 10 && (o->flags & 0x10))) && (o->textLen != 0 || o->drawLen != 0)) {
        o->fa48 = -1;
        if (o->drawCur >= o->draw + o->drawLen) {
            func_020aa908(o, 10, 0);
        } else {
            func_020a95d8(o->drawCur, &o->cur);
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
            func_020aa908(o, 10, 0);
            return;
        }
        func_020a97ec(o->textCur, &o->cur, o->tbl, (o->flags & 0x10) ? 1 : 0);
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
        func_020a9e80(o, tick);
        if (tick != 0) {
            func_020a97ec(o->cmds, &o->cur, o->tbl, (o->flags & 0x10) ? 1 : 0);
        }
    }
    func_020a9b80(o);
    if (o->irq.touch & 1) {
        if (func_0204f69c(data_0213d43c, o->irq.pt, data_02125178, 0x27, &sel) != 0) {
            o->key = sel;
        } else {
            o->key = 0x27;
        }
    } else {
        o->key = 0x27;
    }
}
