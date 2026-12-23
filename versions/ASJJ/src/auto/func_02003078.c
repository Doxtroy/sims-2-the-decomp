/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 unk_00[0x50];
    s32 x;
    s32 y;
} Obj;

typedef struct {
    u16 *id;
    Obj *o;
    s32 a;
    s32 b;
    u8 c;
} ENT;

typedef struct {
    u8 unk_000[0x24];
    u8 src0[0x34];
    u8 src1[0x68];
    ENT tbl0[10];
    ENT tbl1[10];
    u8 unk_250[0xa0];
    u8 st0;
    u8 st1;
    u8 unk_2f2[3];
    u8 f2f5;
    u8 unk_2f6[4];
    u8 f2fa;
    u8 unk_2fb[0xd];
    u8 name0[0x18];
    u8 name1[0xb9];
    s8 f3d9;
    u16 tx;
    u16 ty;
    s16 sel;
    s32 dx;
    s32 dy;
} Self;

typedef struct {
    u8 unk_00[6];
    s8 cmd;
    u8 unk_07[5];
    s8 card;
    s8 sel[0xd];
    u8 unk_12[0x32];
} Player;

typedef struct {
    u8 unk_000[0x220];
    Player pl[2];
    u8 unk_2a8[0x16e];
    u8 f426;
} Net;

extern u8 *data_0213df5c;
extern s32 data_02139a84;

s32 func_020480e4(s32, s32);
s32 *func_020480d8(s32, s32);
void func_0204811c(s32, s32, s32, s32, s32, s32);
void func_020c99a8(void);
void func_02008ca0(Self *, u8 *, ENT *, s32, u8);
void func_02008a58(Self *);
s32 func_020cbaec(void);
s32 func_020c43cc(void);
void func_02007c64(Self *, ENT *, u8);
void func_020081f0(Self *, ENT *, u8, s32, u8);
void func_02050acc(u8 *, s32);
void func_0200367c(Self *, s32);
void func_0201689c(Obj *, s32);

static inline Player *GetPlayer(s32 idx) {
    Net *g = *(Net **) (data_0213df5c + 0x47a4);
    if (idx < 0) {
        idx = func_020c43cc();
    }
    return &g->pl[idx];
}

static inline void Swap(Self *a, u8 y, u8 x) {
    u16 *id;
    Obj *o;
    u8 c;
    u8 i;

    c             = a->tbl1[x].c;
    id            = a->tbl1[x].id;
    o             = a->tbl1[x].o;
    a->tbl1[x].c  = a->tbl1[y].c;
    a->tbl1[x].id = a->tbl1[y].id;
    a->tbl1[x].o  = a->tbl1[y].o;
    a->tbl1[y].c  = c;
    a->tbl1[y].id = id;
    a->tbl1[y].o  = o;
    for (i = 0; i < 10; i++) {
        a->tbl1[i].c = 0;
        if (a->tbl1[i].o != NULL) {
            func_0201689c(a->tbl1[i].o, 1);
        }
    }
}

void func_02003078(Self *a) {
    volatile s32 fr[6]; /* volatile: frame slots the target stores and never reads */
    Net *g;
    u8 cmd;
    u8 st1;
    u8 i;
    s32 e;
    ENT *t;

    g   = *(Net **) (data_0213df5c + 0x47a4);
    cmd = g->pl[1].cmd;
    if (cmd == 6 && g->pl[0].cmd == 6) {
        a->f3d9 = 1;
        if (func_020480e4(data_02139a84, 0) == 2) {
            func_0204811c(data_02139a84, 2, 0, 0xf, func_020480d8(data_02139a84, 0)[2], 0);
            func_0204811c(data_02139a84, 0xc, 1, 0, 0, 0);
        } else {
            func_0204811c(data_02139a84, 0x18, 0, 0, 0, 0);
            func_0204811c(data_02139a84, 0, 1, 0, 0, 0);
        }
        func_020c99a8();
        return;
    }
    if (cmd == 6) {
        g->f426 = 6;
    }
    st1 = a->st1;
    if (st1 == 1) {
        if (cmd == 1) {
            if ((*(Net **) (data_0213df5c + 0x47a4))->pl[1].card == 0) {
                func_02008ca0(a, a->src0, a->tbl1, 0, 1);
            } else {
                func_02008ca0(a, a->src1, a->tbl1, 0, 0);
                func_02008a58(a);
            }
        } else if (cmd == 2) {
            if (a->sel != -1) {
                t = a->tbl1;
                if (st1 == 0) {
                    t = a->tbl0;
                }
                if (t[a->sel].o != NULL) {
                    e              = t[a->sel].a;
                    fr[2]          = e;
                    t[a->sel].o->x = e;
                    e              = t[a->sel].b;
                    fr[3]          = e;
                    t[a->sel].o->y = e;
                    a->sel         = -1;
                }
            }
            a->tx   = 0;
            a->ty   = 0;
            a->sel  = -1;
            e       = 0;
            fr[0]   = e;
            fr[4]   = e;
            a->dx   = e;
            fr[1]   = e;
            fr[5]   = e;
            a->dy   = e;
            a->f2fa = 1;
            for (i = 0; i < 5; i++) {
                if (((s8 *) GetPlayer(func_020cbaec()) + i)[0xd] != -1 &&
                    a->tbl1[((s8 *) GetPlayer(func_020cbaec()) + i)[0xd]].id != NULL) {
                    a->tbl1[((s8 *) GetPlayer(func_020cbaec()) + i)[0xd]].c = 1;
                }
            }
            a->f2f5 = GetPlayer(func_020cbaec())->card;
            func_02007c64(a, a->tbl1, GetPlayer(func_020cbaec())->sel[0]);
        } else if (cmd == 3) {
            if (GetPlayer(func_020cbaec())->card != -1) {
                func_020081f0(a, a->tbl1, GetPlayer(func_020cbaec())->card, 0, 1);
            }
            a->st1 = 0;
            a->st0 = 0;
            if (a->st1 == 0) {
                func_02050acc(a->name0, 0);
            } else {
                func_02050acc(a->name1, 0);
            }
            func_0200367c(a, 0x69f);
        } else if (cmd == 4) {
            Swap(a, GetPlayer(func_020cbaec())->sel[1], GetPlayer(func_020cbaec())->sel[0]);
        }
    } else if (cmd == 4) {
        Swap(a, GetPlayer(func_020cbaec())->sel[1], GetPlayer(func_020cbaec())->sel[0]);
    }
    a->f2fa = 0;
}
