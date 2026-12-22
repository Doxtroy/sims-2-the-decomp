/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef enum {
    K12C = 0x12c000
} E12C;
typedef enum {
    K28 = 0x28000
} E28;
typedef enum {
    K30 = 0x30000
} E30;

typedef struct {
    u8 f0;
    u8 unk_01[0x29];
    u16 h2a;
    u16 h2c;
} GS;

typedef struct {
    s32 w0;
    s32 w4;
} W2;

typedef struct Obj Obj;
typedef struct {
    void (*f0)(Obj *);
    void (*f4)(Obj *);
} ObjVt;
struct Obj {
    ObjVt *vt;
    u8 unk_04[0x4c];
    s32 x;
    s32 y;
    u8 unk_58[0xc];
    s32 v;
};

typedef struct {
    u16 *id;
    Obj *o;
    s32 a;
    s32 b;
    s32 c;
} ENT;

typedef struct {
    s32 total;
    s32 in;
    s32 out;
    u8 flag;
} Money;

typedef struct {
    u8 unk_000[0xc0];
    ENT tbl0[10];
    ENT tbl1[10];
    u8 unk_250[0x74];
    s8 name[5];
    u8 unk_2c9[3];
    s32 score0;
    s32 score1;
    u8 unk_2d4[0x1b];
    s8 f2ef;
    u8 st0;
    u8 st1;
    u8 f2f2;
    u8 unk_2f3;
    u8 mode;
    u8 f2f5;
    u8 f2f6;
    u8 unk_2f7[0xe];
    u8 f305;
    u8 f306;
    u8 f307;
    u8 unk_308[0x68];
    W2 *w370;
    u8 unk_374[0xc];
    Obj *o380;
    u8 unk_384[0x24];
    Obj *o3a8;
    u8 unk_3ac[0x10];
    W2 *w3bc;
    u8 unk_3c0[4];
    W2 *w3c4;
    u8 unk_3c8[0xc];
    u8 f3d4;
    u8 unk_3d5;
    u8 f3d6;
    u8 unk_3d7[2];
    s8 f3d9;
    u16 tx;
    u16 ty;
    s16 sel;
    s32 dx;
    s32 dy;
} Self;

extern GS *data_0213d95c;
extern u8 *data_0213e434;
extern u8 data_0213d7b0[];
extern u8 data_0213d7d4[];
extern void (*data_0211771c[])(void);
extern s32 data_027e0000;

void func_020c400c(u8 *, u8 *);
void func_02003078(Self *);
void func_02002a14(Self *);
void func_0200270c(Self *);
void func_020088e8(Self *);
void func_020089a8(Self *);
void func_0200260c(Self *);
void func_02002464(Self *);
void func_020168a4(Obj *, s32);
s32 func_02007a50(Self *, s32, s32, ENT *, s32);
void func_02008e9c(Self *);
void func_02050af0(u8 *, s32);
void func_0200367c(Self *, s32);
s32 func_02081f88(void *, s32, s32);
void func_020038d4(Self *);

typedef struct {
    s32 v[36];
} Frame;

static inline void AddMoney(Money *m, s32 n) {
    m->total += n;
    if (m->total > 999999) {
        m->total = 999999;
    } else if (m->total < 0) {
        m->total = 0;
    }
    if (n > 0) {
        m->flag = 1;
        m->in += n;
        if (m->in > 999999 || m->in < 0) {
            m->in = 999999;
        }
    } else {
        m->out -= n;
        if (m->out > 999999 || m->out < 0) {
            m->out = 999999;
        }
    }
}

void func_02001acc(Self *a) {
    s32 touched;
    volatile Frame fr; /* volatile: frame slots the target stores and never reads */
    u8 st0;
    u8 st1;
    ENT *t1;
    u8 i;
    u8 j;
    u8 m;
    Obj *o;
    volatile Obj *vo; /* volatile: target reloads the fields */
    s32 e;
    s32 sx;
    s32 sy;
    ENT *tbl;
    ENT *en;
    E12C e12c;
    u16 pts;

    st0 = a->st0;
    st1 = a->st1;
    if (a->mode != 0) {
        (*(u8 **) (data_0213e434 + 0x479c))[0x426] = 0;
        (*(u8 **) (data_0213e434 + 0x479c))[0x42c] = 0;
        func_020c400c(*(u8 **) (data_0213e434 + 0x479c) + 0x434, data_0213d7d4 + *(s32 *) (data_0213d7b0 + 0xa4) * 0x30);
        if (a->mode == 1) {
            func_02003078(a);
        } else if (a->mode == 2) {
            func_02002a14(a);
        }
        if (a->f3d9 == 1) {
            u8 *p = *(u8 **) (data_0213e434 + 0x479c);
            if (p != NULL) {
                p[0x426] = 6;
            }
            return;
        }
    }
    touched = 0;
    {
        GS *g = data_0213d95c;
        if (((u32) (g->f0 << 27) >> 31) != 0 && a->f306 == 0) {
            u32 x = (u8) g->h2a;
            u32 y = (u8) g->h2c;
            if (x >= 0x9a && x <= 0xca && y >= 0x24 && y <= 0x3c) {
                touched = 1;
            }
        }
    }
    func_0200270c(a);
    if (a->f305 == 0) {
        data_0211771c[a->st0]();
    } else {
        o = a->o380;
        if (o != NULL) {
            e        = o->v;
            fr.v[24] = e;
            o->y     = o->y + e;
            e        = -0x30000;
            fr.v[9]  = e;
            fr.v[25] = e;
            o        = a->o380;
            if (o->y <= e) {
                if (o != NULL) {
                    o->vt->f4(o);
                }
                a->o380 = NULL;
                a->f305 = 0;
                if (a->mode != 0) {
                    (*(u8 **) (data_0213e434 + 0x479c))[0x426] = a->f2f6;
                    for (j = 0; j < 5; j++) {
                        (*(u8 **) (data_0213e434 + 0x479c) + j)[0x42d] = a->name[j];
                    }
                    (*(u8 **) (data_0213e434 + 0x479c))[0x42c] = a->f2f5;
                }
            }
        }
    }
    if (st0 != a->st0) {
        func_020088e8(a);
    } else if (a->st0 == 1) {
        if (((a->st1 == 0 || a->f2f2 == 1) && a->mode == 0) || (a->st1 == 0 && a->mode == 1) ||
            (a->st1 == 1 && a->mode == 2)) {
            a->w370->w4 |= 1;
        } else {
            a->w370->w4 &= ~1;
        }
    } else {
        a->w370->w4 &= ~1;
    }
    if (st1 != a->st1) {
        func_020089a8(a);
    }
    o = a->o3a8;
    if (o != NULL) {
        e        = o->v;
        fr.v[10] = e;
        o->y     = o->y + e;
        e12c     = K12C;
        fr.v[0]  = e12c;
        fr.v[11] = e12c;
        o        = a->o3a8;
        if (o->y > e12c) {
            if (o != NULL) {
                o->vt->f4(o);
            }
            a->o3a8 = NULL;
        }
    }
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    if (a->f3d4 != 0) {
        func_0200260c(a);
    }
    func_02002464(a);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    m = a->mode;
    if (m != 0) {
        u8 s = a->st1;
        if ((s == 0 && m == 2) || (s == 1 && m == 1)) {
            if (((u32) (data_0213d95c->f0 << 27) >> 31) != 0 && a->f306 == 0) {
                a->tx  = data_0213d95c->h2a;
                a->ty  = data_0213d95c->h2c;
                a->sel = -1;
                t1     = a->tbl1;
                if (a->st1 == 1) {
                    t1 = a->tbl0;
                }
                for (i = 0; i < 10; i++) {
                    en = &t1[i];
                    if (en->id != 0 && en->o != NULL) {
                        func_020168a4(en->o, 1);
                        vo       = en->o;
                        e        = vo->x;
                        fr.v[12] = e;
                        sx       = a->tx << 12;
                        if (sx >= e) {
                            e        = vo->y;
                            fr.v[13] = e;
                            sy       = a->ty << 12;
                            if (sy >= e) {
                                E28 k28  = K28;
                                fr.v[2]  = k28;
                                fr.v[26] = k28;
                                e        = vo->x + k28;
                                fr.v[1]  = e;
                                fr.v[14] = e;
                                if (sx <= e) {
                                    E30 k30  = K30;
                                    fr.v[4]  = k30;
                                    fr.v[27] = k30;
                                    e        = vo->y + k30;
                                    fr.v[3]  = e;
                                    fr.v[15] = e;
                                    if (sy <= e) {
                                        a->sel = i;
                                        func_020168a4(en->o, 0);
                                    }
                                }
                            }
                        }
                    }
                }
                if (a->sel != -1) {
                    e        = t1[a->sel].o->x;
                    fr.v[28] = e;
                    e        = (a->tx << 12) - e;
                    fr.v[5]  = e;
                    fr.v[16] = e;
                    a->dx    = e;
                    e        = t1[a->sel].o->y;
                    fr.v[29] = e;
                    e        = (a->ty << 12) - e;
                    fr.v[6]  = e;
                    fr.v[17] = e;
                    a->dy    = e;
                }
            }
            if (((u32) (data_0213d95c->f0 << 29) >> 31) != 0 && a->f306 == 0 && a->sel != -1) {
                tbl = a->tbl1;
                if (a->st1 == 1) {
                    tbl = a->tbl0;
                }
                a->tx            = data_0213d95c->h2a;
                a->ty            = data_0213d95c->h2c;
                e                = a->dx;
                fr.v[30]         = e;
                e                = (a->tx << 12) - e;
                fr.v[7]          = e;
                fr.v[18]         = e;
                tbl[a->sel].o->x = e;
                e                = a->dy;
                fr.v[31]         = e;
                e                = (a->ty << 12) - e;
                fr.v[8]          = e;
                fr.v[19]         = e;
                tbl[a->sel].o->y = e;
            }
            if (((u32) (data_0213d95c->f0 << 26) >> 31) != 0 && a->f306 == 0 && a->sel != -1) {
                tbl = a->tbl1;
                if (a->st1 == 1) {
                    tbl = a->tbl0;
                }
                e                = tbl[a->sel].a;
                fr.v[20]         = e;
                tbl[a->sel].o->x = e;
                e                = tbl[a->sel].b;
                fr.v[21]         = e;
                tbl[a->sel].o->y = e;
                func_02007a50(a, a->tx, a->ty, tbl, a->sel);
                a->sel = -1;
            }
        } else {
            if (a->sel != -1) {
                tbl = a->tbl1;
                if (s == 0) {
                    tbl = a->tbl0;
                }
                if (tbl[a->sel].o != NULL) {
                    e                = tbl[a->sel].a;
                    fr.v[32]         = e;
                    tbl[a->sel].o->x = e;
                    e                = tbl[a->sel].b;
                    fr.v[33]         = e;
                    tbl[a->sel].o->y = e;
                    a->sel           = -1;
                }
            }
            a->tx    = 0;
            a->ty    = 0;
            a->sel   = -1;
            e        = 0;
            fr.v[22] = e;
            fr.v[34] = e;
            a->dx    = e;
            fr.v[23] = e;
            fr.v[35] = e;
            a->dy    = e;
        }
    }
    if (a->f2ef != 2) {
        if (a->mode == 0) {
            func_02008e9c(a);
        } else if (((s8 *) *(u8 **) (data_0213e434 + 0x479c))[0x426] == 0) {
            func_02008e9c(a);
        }
    }
    if ((a->score0 >= 200 || a->score1 >= 200 || touched != 0) && a->f307 == 0) {
        a->f3d6 = 0;
        if (a->score0 >= 200) {
            func_02050af0((u8 *) a + 0x308, 0);
            func_0200367c(a, 0xa1e);
            if (a->f2f2 == 0) {
                pts = (u16) (a->score0 - a->score1) * 4;
                if (func_02081f88(data_0213e434 + 0x21dc, 0x866, -1) != 0) {
                    pts *= 2;
                }
                AddMoney((Money *) (data_0213e434 + 0x2f60), pts);
            }
        } else if (a->score1 >= 200) {
            func_02050af0((u8 *) a + 0x320, 0);
            func_0200367c(a, 0xa1e);
        } else {
            func_0200367c(a, 0xa1d);
            a->f3d6 = 1;
            a->w3bc->w4 |= 1;
            a->w3c4->w4 |= 1;
        }
        a->f307 = 1;
    }
    func_020038d4(a);
}
