/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u32 f0;
    u8 p4[0x10];
    s32 f14;
    u8 p18[0xc];
} X;

typedef struct {
    u8 p0[0xc];
    u8 *fc;
    u8 *f10;
    void *f14;
    u8 p18[8];
} Q;

typedef struct {
    u8 f0;
    u8 f1;
    u8 volcol;
    u8 cmd;
    u8 param;
    u8 vol;
    u8 f6;
    u8 f7;
    u8 slot;
    u8 f9;
    u8 fa;
    u8 fb;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 p17;
    u8 f18;
    u8 f19;
    u8 f1a;
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u8 p1e;
    u8 f1f : 4;
    u8 f1fh : 4;
    u8 f20;
    u8 w0 : 2;
    u8 w1 : 2;
    u8 w2 : 2;
    u8 w3 : 2;
    u8 f22;
    u8 p23;
} Y;

typedef struct {
    u32 f0;
    u8 p4[2];
    u8 vol;
    u8 f7;
    u8 note;
    u8 x;
    u8 a;
    u8 fl;
    u8 pc[4];
    u8 cnt;
    u8 m : 2;
    u8 n : 2;
    u8 rest : 4;
    u8 p12[0xe];
} E;

typedef struct {
    X *xs;
    Q *q;
    u8 *f8;
    u8 **fc;
    u8 p10[0x12];
    u16 h22;
    u8 p24[6];
    u8 f2a;
    u8 f2b;
    u8 gvol;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 p30[4];
    u8 f34;
    u8 f35;
    u8 p36;
    u8 f37;
    u8 p38[3];
    u8 id;
    Y ys[64];
    E es[1];
} G;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
} C;

typedef struct {
    u8 v[3];
} T3;

typedef void (*FP3)(s32, s32, s32);

extern G *data_021424d4;
extern FP3 data_021424d8;
extern s32 *data_02136bac;
extern T3 data_02136ba0;
extern u8 data_02142848[];
extern C data_02142548[];

s32 func_020d0620(s32, s32);
s32 func_020d0a1c(u8 *, s32, u32);
void func_020d0e9c(u8, u32);
void func_020d41e4(u8, u16);

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

void func_020d19c0(s32 idx) {
    Y *e;
    E *p;
    C *c;
    s32 i;
    s32 t;
    u32 x;
    G *save;
    G *g;
    s32 j;

    e = &data_021424d4->ys[idx];
    if (e->slot != 0xff) {
        p = GetE(data_021424d4, e->slot);
    } else {
        p = 0;
    }
    if (!(e->f22 & 8)) {
        return;
    }
    if (e->cmd == 4 || e->cmd == 11 || e->cmd == 12) {
        if (e->param == 0) {
            e->param = e->fb;
        } else {
            e->fb = e->param;
        }
        if (e->param != 0) {
            e->f22 |= func_020d0a1c(&e->vol, e->param, 0x40);
            if (p != 0) {
                p->vol = e->vol;
                p->m |= 2;
            }
        }
    }
    switch (e->cmd) {
        case 1:
            if (e->param == 0) {
                return;
            }
            data_021424d4->f2e = e->param;
            data_021424d4->f2a = data_021424d4->f2e;
            return;
        case 2:
            data_021424d4->f35 = e->param;
            data_021424d4->f34 = 0;
            data_021424d4->h22 = 0;
            return;
        case 3:
            data_021424d4->f34 = e->param;
            data_021424d4->h22 = 0;
            return;
        case 5:
            if (e->param == 0) {
                e->param = e->f10;
            } else {
                e->f10 = e->param;
            }
            if ((e->param >> 4) == 0xf) {
                if (p == 0) {
                    return;
                }
                p->f0 = func_020d0620(p->f0, -((e->param & 0xf) << 2));
                if (p->f0 < 0x20) {
                    func_020d0e9c(e->slot, 0);
                }
                p->m |= 1;
                return;
            }
            if ((e->param >> 4) == 0xe) {
                if (p == 0) {
                    return;
                }
                p->f0 = func_020d0620(p->f0, -(e->param & 0xf));
                if (p->f0 < 0x20) {
                    func_020d0e9c(e->slot, 0);
                }
                p->m |= 1;
                return;
            }
            e->f22 |= 0x10;
            return;
        case 6:
            if (e->param == 0) {
                e->param = e->f10;
            } else {
                e->f10 = e->param;
            }
            if ((e->param >> 4) == 0xf) {
                if (p == 0) {
                    return;
                }
                p->f0 = func_020d0620(p->f0, (e->param & 0xf) << 2);
                if (p->f0 > 0x3fff800) {
                    func_020d0e9c(e->slot, 0);
                }
                p->m |= 1;
                return;
            }
            if ((e->param >> 4) == 0xe) {
                if (p == 0) {
                    return;
                }
                p->f0 = func_020d0620(p->f0, e->param & 0xf);
                if (p->f0 > 0x3fff800) {
                    func_020d0e9c(e->slot, 0);
                }
                p->m |= 1;
                return;
            }
            e->f22 |= 0x10;
            return;
        case 7:
            e->f22 |= 0x10;
            if (e->param == 0) {
                e->param = e->f11;
            } else {
                e->f11 = e->param;
            }
        case 12:
            if (e->f1 == 0) {
                return;
            }
            if (e->f0 >= 0x78) {
                return;
            }
            t     = data_021424d4->xs[data_021424d4->q[e->f1].f10[e->f0]].f14 / 64;
            t     = t * (data_02136bac[data_021424d4->q[e->f1].fc[e->f0]] / 64);
            e->fc = t / 16;
            return;
        case 8:
            e->f22 |= 0x10;
            if ((e->param & 0xf) != 0) {
                e->f15 = (e->param & 0xf) << 2;
            }
            if ((e->param & 0xf0) == 0) {
                return;
            }
            e->f14 = (e->param >> 4) << 2;
            return;
        case 9:
            e->f22 |= 0x10;
            if (p == 0) {
                return;
            }
            p->cnt = 0;
            return;
        case 10:
            e->f22 |= 0x10;
            if (e->param == 0) {
                e->param = e->f1c;
            } else {
                e->f1c = e->param;
            }
            if (p == 0) {
                return;
            }
            if (data_021424d4->f2f & 0x10) {
                p->cnt = 0;
            } else {
                p->cnt = 2;
            }
            return;
        case 11:
            e->f22 |= 0x10;
            return;
        case 13:
            e->f6 = e->param > 0x40 ? 0x40 : e->param;
            if (p == 0) {
                return;
            }
            p->m |= 2;
            return;
        case 14:
            if (e->param == 0) {
                e->param = e->f18;
            } else {
                e->f18 = e->param;
            }
            if (e->param == 0) {
                return;
            }
            e->f22 |= func_020d0a1c(&e->f6, e->param, 0x40);
            if (p == 0) {
                return;
            }
            p->m |= 2;
            return;
        case 15:
            if (e->param == 0) {
                e->param = e->f12;
            } else {
                e->f12 = e->param;
            }
            if (!(e->f22 & 1)) {
                return;
            }
            if (e->slot == 0xff) {
                return;
            }
            c = &data_02142548[e->slot];
            c->f0 += *(u16 *) &e->f12 << 8;
            if (c->f0 < c->f10) {
                return;
            }
            if (c->f14 == 0) {
                c->f0 = 0;
            } else {
                c->f0 = c->f10 - c->f14;
            }
            return;
        case 16:
            if (e->param == 0) {
                e->param = e->f19;
            } else {
                e->f19 = e->param;
            }
            if (e->param == 0) {
                return;
            }
            e->f22 |= func_020d0a1c(&e->f7, e->param, 0x40);
            if (p == 0) {
                return;
            }
            p->f7 = e->f7;
            p->m |= 2;
            return;
        case 17:
            e->f22 = 0x10;
            if (e->param == 0) {
                e->param = e->f20;
            } else {
                e->f20 = e->param;
            }
            if (e->param == 0) {
                return;
            }
            if (p == 0) {
                return;
            }
            p->cnt = e->param & 0xf;
            return;
        case 18:
            e->f22 = 0x10;
            if ((e->param & 0xf) != 0) {
                e->f16 = (e->f16 & 0xf0) | (e->param & 0xf);
            }
            if ((e->param & 0xf0) != 0) {
                e->f16 = (e->f16 & 0xf) | (e->param & 0xf0);
            }
            return;
        case 19:
            if (e->param == 0) {
                e->param = e->f1a;
            } else {
                e->f1a = e->param;
            }
            switch (e->param >> 4) {
                case 3:
                    if ((e->param & 0xf) < 4) {
                        e->w0 = e->param & 0xf;
                    }
                    return;
                case 4:
                    if ((e->param & 0xf) < 4) {
                        e->w1 = e->param & 0xf;
                    }
                    return;
                case 5:
                    if ((e->param & 0xf) < 4) {
                        e->w2 = e->param & 0xf;
                    }
                    return;
                case 6:
                    data_021424d4->f37 = e->param & 0xf;
                    return;
                case 7:
                    switch (e->param & 0xf) {
                        case 0:
                        case 1:
                        case 2: {
                            T3 tbl = data_02136ba0;
                            for (i = data_02142848[0x10] - 1; i >= 0; i--) {
                                if (idx == data_021424d4->es[i].a) {
                                    func_020d0e9c((u8) i, tbl.v[e->param]);
                                }
                            }
                            return;
                        }
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            if (p == 0) {
                                return;
                            }
                            p->n = (e->param & 0xf) - 3;
                            return;
                        case 7:
                            if (p == 0) {
                                return;
                            }
                            p->fl &= ~8;
                            return;
                        case 8:
                            if (p == 0) {
                                return;
                            }
                            if (data_021424d4->q[e->f1].f14 == 0) {
                                return;
                            }
                            p->fl |= 8;
                            return;
                    }
                    return;
                case 8:
                    e->f7 = ((e->param & 0xf) * 0x40000) >> 16;
                    if (p == 0) {
                        return;
                    }
                    p->f7 = e->f7;
                    p->m |= 2;
                    return;
                case 10:
                    e->f13 = e->param & 0xf;
                    return;
                case 11:
                    if ((e->param & 0xf) == 0) {
                        e->f9 = data_021424d4->fc[data_021424d4->f8[data_021424d4->f2b]][0] - data_021424d4->h22;
                        return;
                    }
                    if (e->fa == 0) {
                        e->fa = (e->param & 0xf) + 1;
                        return;
                    }
                    e->fa--;
                    if (e->fa != 0) {
                        return;
                    }
                    data_021424d4->f34 = e->f9;
                    data_021424d4->f35 = data_021424d4->f2b;
                    data_021424d4->h22 = 0;
                    return;
                case 12:
                    if (p == 0) {
                        return;
                    }
                    p->cnt = e->param & 0xf;
                    if (p->cnt == 0) {
                        e->param |= e->f1f;
                        p->cnt = e->f1f;
                    } else {
                        e->f1f = p->cnt;
                    }
                    e->f22 |= 0x10;
                    return;
            }
            break;
        case 20:
            if (e->param == 0) {
                e->param = e->f1d;
            } else {
                e->f1d = e->param;
            }
            if (e->param < 0x20) {
                e->f22 |= 0x10;
                return;
            }
            func_020d41e4(data_021424d4->id, e->param);
            return;
        case 21:
            e->f22 |= 0x10;
            if ((e->param & 0xf) != 0) {
                e->f15 = (e->param & 0xf) << 2;
            }
            if ((e->param & 0xf0) == 0) {
                return;
            }
            e->f14 = e->param >> 4;
            return;
        case 23:
            if (e->param == 0) {
                e->param = e->f1b;
            } else {
                e->f1b = e->param;
            }
            e->f22 |= func_020d0a1c(&data_021424d4->gvol, e->param, 0x80);
            for (j = data_02142848[0x10] - 1; j >= 0; j--) {
                g = data_021424d4;
                if (g->id == data_02142848[j + 0x634] && data_02142548[j].f0 != 0) {
                    g->es[j].m |= 2;
                }
            }
            return;
        case 24:
            e->f7 = (u32) (e->param * 0x10101) >> 18;
            if (p == 0) {
                return;
            }
            p->f7 = e->f7;
            p->m |= 2;
            return;
        case 26:
            e->f22 |= 0x10;
            x = e->param;
            if (data_021424d8 != 0) {
                save = data_021424d4;
                data_021424d8(4, x, 1);
                data_021424d4 = save;
            }
            return;
    }
}
