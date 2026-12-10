/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u32 f0;
    u8 p4[0x10];
    s32 f14;
    u8 p18[0xc];
} X;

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
    u32 fc;
    u8 f10;
    u8 p11[3];
    u8 f14;
    u8 p15[0xd];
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
    u8 pa[5];
    u8 ff;
    u8 cnt;
    u8 m : 2;
    u8 rest : 6;
    u8 p12[0xe];
} E;

typedef struct {
    X *xs;
    u8 p4[0x22];
    u8 nch;
    u8 p27[3];
    u8 f2a;
    u8 p2b;
    u8 gvol;
    u8 f2d;
    u8 f2e;
    u8 p2f[0xc];
    u8 id;
    Y ys[64];
    E es[1];
} G;

typedef struct {
    s32 v[6];
} C;

typedef void (*FP3)(s32, s32, s32);

extern G *data_021424d4;
extern FP3 data_021424d8;
extern s32 *data_02136bac;
extern u8 data_02142848[];
extern C data_02142548[];

u32 func_020d0620(u32, s32);
void func_020d0974(u8);
void func_020d0e9c(u8, u32);
void func_020d25f8(u8);
void func_020d2720(u8, u8);
void func_020d23a4(u8);
void func_020d41e4(u8, u16);

void func_020d11c4(void) {
    s32 i;
    s32 j;
    G *g;
    G *g2;
    Y *e;
    E *p;
    G *save;
    u8 x;
    s32 t;
    u32 v;
    u8 *gv;

    for (i = data_021424d4->nch - 1; i >= 0; i--) {
        g = data_021424d4;
        e = &g->ys[i];
        if (e->slot != 0xff) {
            p = &g->es[e->slot];
        } else {
            p = NULL;
        }
        if (e->f22 & 0x10) {
            if (p != NULL) {
                switch (e->cmd) {
                    case 5:
                        p->f0 = func_020d0620(p->f0, -(e->param << 2));
                        if (p->f0 < 0x20) {
                            func_020d0e9c(e->slot, 0);
                        }
                        p->m |= 1;
                        break;
                    case 6:
                        p->f0 = func_020d0620(p->f0, e->param << 2);
                        if (p->f0 > 0x3fff800) {
                            func_020d0e9c(e->slot, 0);
                        }
                        p->m |= 1;
                        break;
                    case 9:
                        p->cnt--;
                        if (p->cnt == 0) {
                            p->cnt = (e->param & 0xf) | 0x80;
                            p->m |= 2;
                        } else if (p->cnt == 0x80) {
                            p->cnt = e->param >> 4;
                            p->m |= 2;
                        }
                        break;
                    case 10:
                        switch (p->cnt) {
                            case 0:
                                p->cnt = 1;
                                p->f0 =
                                    data_021424d4->xs[p->x].f14 / 64 * (data_02136bac[p->note + (e->param & 0xf)] / 64) / 16;
                                break;
                            case 1:
                                p->cnt = 2;
                                p->f0 =
                                    data_021424d4->xs[p->x].f14 / 64 * (data_02136bac[p->note + (e->param >> 4)] / 64) / 16;
                                break;
                            case 2:
                                p->cnt = 0;
                                p->f0  = data_021424d4->xs[p->x].f14 / 64 * (data_02136bac[p->note] / 64) / 16;
                                break;
                        }
                        p->m |= 1;
                        break;
                    case 17:
                        p->cnt--;
                        if (p->cnt == 0) {
                            p->cnt = e->param & 0xf;
                            func_020d25f8((u8) i);
                            v = e->param >> 4;
                            if (v < 8) {
                                if (v != 0) {
                                    if (v <= 5) {
                                        e->vol = e->vol - (u8) (1 << (v - 1));
                                    } else if (v == 6) {
                                        e->vol = (e->vol * 0xaaaa) >> 16;
                                    } else {
                                        e->vol = e->vol >> 1;
                                    }
                                    if (e->vol > 0x40) {
                                        e->vol = 0;
                                    }
                                }
                            } else if (v != 8) {
                                if (v <= 0xd) {
                                    e->vol = e->vol + (u8) (1 << (v - 0xd));
                                } else if (v == 0xe) {
                                    e->vol = e->vol + (u8) (e->vol >> 1);
                                } else {
                                    e->vol = e->vol << 1;
                                }
                                if (e->vol > 0x40) {
                                    e->vol = 0x40;
                                }
                            }
                            p->vol = e->vol;
                            p->m |= 3;
                        }
                        break;
                    case 18:
                        p->cnt++;
                        p->m |= 2;
                        break;
                    case 19:
                        if ((e->param >> 4) == 0xc) {
                            g2 = data_021424d4;
                            if (g2->f2a != g2->f2e) {
                                p->cnt--;
                                if (p->cnt == 0) {
                                    e->f22 &= ~0x10;
                                    func_020d0e9c(e->slot, 0);
                                }
                            }
                        }
                        break;
                    case 20:
                        x = e->param;
                        if (x < 0x10) {
                            g2 = data_021424d4;
                            func_020d41e4(g2->id, g2->f2d + x);
                        } else {
                            g2 = data_021424d4;
                            func_020d41e4(g2->id, g2->f2d - (x - 0x10));
                        }
                        break;
                    case 23:
                        x  = e->param;
                        gv = &g->gvol;
                        if ((x & 0xf0) == 0) {
                            if (*gv > x) {
                                *gv = *gv - x;
                            } else {
                                *gv = 0;
                            }
                        } else if ((x & 0xf) == 0) {
                            *gv = *gv + (x >> 4);
                            if (*gv > 0x80) {
                                *gv = 0x80;
                            }
                        }
                        for (j = data_02142848[0x10] - 1; j >= 0; j--) {
                            g2 = data_021424d4;
                            if (g2->id == data_02142848[j + 0x634] && data_02142548[j].v[0] != 0) {
                                g2->es[j].m |= 2;
                            }
                        }
                        break;
                    case 25:
                        p->cnt++;
                        p->m |= 2;
                        break;
                }
                if (e->cmd == 7 || e->cmd == 0xc) {
                    func_020d0974((u8) i);
                }
                if (e->cmd == 8 || e->cmd == 0x15 || e->cmd == 0xb) {
                    p->ff = p->ff + e->f14;
                    p->m |= 1;
                }
            }
            switch (e->cmd) {
                case 4:
                case 11:
                case 12:
                    x = e->fb;
                    if ((x & 0xf0) == 0) {
                        if (e->vol > x) {
                            e->vol = e->vol - x;
                        } else {
                            e->vol = 0;
                        }
                    } else if ((x & 0xf) == 0) {
                        e->vol = e->vol + (x >> 4);
                        if (e->vol > 0x40) {
                            e->vol = 0x40;
                        }
                    }
                    if (p != NULL) {
                        p->vol = e->vol;
                        p->m |= 2;
                    }
                    break;
                case 14:
                    x = e->param;
                    if ((x & 0xf0) == 0) {
                        if (e->f6 > x) {
                            e->f6 = e->f6 - x;
                        } else {
                            e->f6 = 0;
                        }
                    } else if ((x & 0xf) == 0) {
                        e->f6 = e->f6 + (x >> 4);
                        if (e->f6 > 0x40) {
                            e->f6 = 0x40;
                        }
                    }
                    if (p != NULL) {
                        p->m |= 2;
                    }
                    break;
                case 16:
                    x = e->param;
                    if ((x & 0xf0) == 0) {
                        if (e->f7 > x) {
                            e->f7 = e->f7 - x;
                        } else {
                            e->f7 = 0;
                        }
                    } else if ((x & 0xf) == 0) {
                        e->f7 = e->f7 + (x >> 4);
                        if (e->f7 > 0x40) {
                            e->f7 = 0x40;
                        }
                    }
                    if (p != NULL) {
                        p->f7 = e->f7;
                        p->m |= 2;
                    }
                    break;
                case 19:
                    x = e->param;
                    if ((x >> 4) == 0xd) {
                        g2 = data_021424d4;
                        if (g2->f2a != g2->f2e) {
                            e->param = x - 1;
                            if ((e->param & 0xf) == 0) {
                                e->f22 &= ~0x10;
                                if ((e->f22 & 0x20) && e->volcol >= 0xc1 && e->volcol <= 0xca) {
                                    t = 1;
                                } else {
                                    t = 0;
                                }
                                func_020d2720((u8) i, t);
                                func_020d23a4((u8) i);
                            }
                        }
                    }
                    break;
                case 26:
                    x = e->param;
                    if (data_021424d8 != NULL) {
                        save = data_021424d4;
                        data_021424d8(4, x, 0);
                        data_021424d4 = save;
                    }
                    break;
            }
        }
        if (e->f22 & 0x20) {
            x = e->volcol;
            if (x <= 0x5e) {
                e->vol = e->vol + (x - 0x55);
                if (e->vol > 0x40) {
                    e->vol = 0x40;
                }
                if (p != NULL) {
                    p->vol = e->vol;
                    p->m |= 2;
                }
            } else if (x <= 0x68) {
                e->vol = e->vol - (x - 0x5f);
                if (e->vol > 0x40) {
                    e->vol = 0;
                }
                if (p != NULL) {
                    p->vol = e->vol;
                    p->m |= 2;
                }
            } else if (p != NULL) {
                if (x <= 0x72) {
                    p->m |= 1;
                    p->f0 = func_020d0620(p->f0, -(e->f10 << 2));
                    if (p->f0 < 0x20) {
                        func_020d0e9c(e->slot, 0);
                    }
                } else if (x <= 0x7c) {
                    p->m |= 1;
                    p->f0 = func_020d0620(p->f0, e->f10 << 2);
                    if (p->f0 > 0x3fff800) {
                        func_020d0e9c(e->slot, 0);
                    }
                } else if (x <= 0xca) {
                    func_020d0974((u8) i);
                } else if (x <= 0xd4) {
                    p->m |= 1;
                    p->ff = p->ff + e->f14;
                }
            }
        }
    }
}
