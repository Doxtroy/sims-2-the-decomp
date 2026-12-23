/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[0x50];
    s32 x;
    s32 y;
} Obj;

typedef struct {
    u16 *id;
    Obj *o;
    s32 a;
    s32 b;
    u8 flag;
} ENT;

typedef struct {
    u8 pad[6];
    s8 f6;
    u8 pad7[5];
    s8 fc;
    s8 fd[5];
    u8 pad12[0x32];
} Player;

typedef struct {
    u8 unk_000[0x24];
    u8 deck0[0x34];
    u8 deck1[0x68];
    ENT tbl0[10];
    ENT tbl1[10];
    u8 unk_250[0xa0];
    u8 st0;
    u8 st1;
    u8 f2f2;
    u8 unk_2f3;
    u8 mode;
    u8 f2f5;
    u8 unk_2f6[4];
    u8 f2fa;
    u8 unk_2fb[0xd];
    u8 s308[0x18];
    u8 s320[0x18];
    u8 unk_338[0xa1];
    s8 f3d9;
    u16 tx;
    u16 ty;
    s16 sel;
    s32 dx;
    s32 dy;
} Self;

extern u8 *data_0213df5c;
extern void *data_02139a84;

s32 func_020cbaec(void);
s32 func_020c43cc(void);
s32 func_020480e4(void *, s32);
u8 *func_020480d8(void *, s32);
void func_0204811c(void *, s32, s32, s32, s32, s32);
void func_020c99a8(void);
void func_02008ca0(Self *, u8 *, ENT *, s32, s32);
void func_02008a58(Self *);
void func_02007c64(Self *, ENT *, u8);
void func_020081f0(Self *, ENT *, u8, s32, s32);
void func_02050acc(u8 *, s32);
void func_0200367c(Self *, s32);
void func_0201689c(Obj *, s32);

static inline Player *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (data_0213df5c + 0x47a4);
    if (idx < 0) {
        idx = func_020c43cc();
    }
    return (Player *) (g + 0x220 + idx * 0x4c);
}

static inline void Swap(Self *a, u8 i, u8 j) {
    u8 k;
    u8 flag;
    u16 *id;
    Obj *o;

    flag            = a->tbl0[i].flag;
    id              = a->tbl0[i].id;
    o               = a->tbl0[i].o;
    a->tbl0[i].flag = a->tbl0[j].flag;
    a->tbl0[i].id   = a->tbl0[j].id;
    a->tbl0[i].o    = a->tbl0[j].o;
    a->tbl0[j].flag = flag;
    a->tbl0[j].id   = id;
    a->tbl0[j].o    = o;
    for (k = 0; k < 10; k++) {
        a->tbl0[k].flag = 0;
        if (a->tbl0[k].o != NULL) {
            func_0201689c(a->tbl0[k].o, 1);
        }
    }
}

void func_02002a14(Self *a) {
    volatile s32 fr[6];
    u8 st;
    u8 i;
    ENT *t;
    s32 e;

    st = GetPlayer(func_020cbaec())->f6;
    if (st == 6 && (*(s8 **) (data_0213df5c + 0x47a4))[0x272] == 6) {
        a->f3d9 = 1;
        if (func_020480e4(data_02139a84, 0) == 2) {
            func_0204811c(data_02139a84, 2, 0, 0xf, *(s32 *) (func_020480d8(data_02139a84, 0) + 8), 0);
            func_0204811c(data_02139a84, 0xc, 1, 0, 0, 0);
        } else {
            func_0204811c(data_02139a84, 0x18, 0, 0, 0, 0);
            func_0204811c(data_02139a84, 0, 1, 0, 0, 0);
        }
        func_020c99a8();
        return;
    }
    if (st == 6) {
        (*(u8 **) (data_0213df5c + 0x47a4))[0x426] = 6;
    }
    if (a->st1 == 0) {
        if (st == 1) {
            if (GetPlayer(func_020cbaec())->fc == 0) {
                func_02008ca0(a, a->deck0, a->tbl0, 0, 1);
            } else {
                func_02008ca0(a, a->deck1, a->tbl0, 0, 0);
                func_02008a58(a);
            }
        } else if (st == 2) {
            a->f2fa = 1;
            if (a->sel != -1) {
                t = a->tbl1;
                if (a->st1 == 0) {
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
            a->tx  = 0;
            a->ty  = 0;
            a->sel = -1;
            e      = 0;
            fr[0]  = e;
            fr[4]  = e;
            a->dx  = e;
            fr[1]  = e;
            fr[5]  = e;
            a->dy  = e;
            for (i = 0; i < 5; i++) {
                if (GetPlayer(func_020cbaec())->fd[i] != -1 && a->tbl0[GetPlayer(func_020cbaec())->fd[i]].id != NULL) {
                    a->tbl0[GetPlayer(func_020cbaec())->fd[i]].flag = 1;
                }
            }
            a->f2f5 = GetPlayer(func_020cbaec())->fc;
            func_02007c64(a, a->tbl0, GetPlayer(func_020cbaec())->fd[0]);
        } else if (st == 3) {
            if (GetPlayer(func_020cbaec())->fc != -1) {
                func_020081f0(a, a->tbl0, GetPlayer(func_020cbaec())->fc, 0, 1);
            }
            a->st1 = 1;
            a->st0 = 0;
            if (a->st1 == 0) {
                func_02050acc(a->s308, 0);
            } else {
                func_02050acc(a->s320, 0);
            }
            func_0200367c(a, 0x69f);
        } else if (st == 4) {
            u8 x = GetPlayer(func_020cbaec())->fd[0];
            Swap(a, x, GetPlayer(func_020cbaec())->fd[1]);
        }
    } else if (st == 4) {
        u8 x = GetPlayer(func_020cbaec())->fd[0];
        Swap(a, x, GetPlayer(func_020cbaec())->fd[1]);
    }
    a->f2fa = 0;
}
