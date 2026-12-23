/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} H16;

typedef struct {
    u16 a, b, c, d;
} Box;

typedef struct Spr {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x14 - 8];
    s32 attr;
    u8 pad18[0x74 - 0x18];
    struct Spr *sub;
    u8 pad78[0x80 - 0x78];
    u8 anim;
    u8 frame;
    u8 dirty;
    u8 pad83[0x8c - 0x83];
    u8 hit;
    u8 pad8d[0x9c - 0x8d];
    u8 who[3];
    u8 count;
} Spr;

typedef struct {
    Spr *a;
    Spr *b;
    Spr *c[4];
    u8 pad18[0x28 - 0x18];
    u8 flags;
    u8 pad29[3];
} Need;

typedef struct {
    s32 text;
    Spr *cards[5];
    s32 name;
    u8 hand[5];
    u8 pick;
    u8 score;
    u8 flags;
    u8 pad24[4];
} Player;

typedef struct {
    u8 pad0[8];
    u32 next;
    s32 step;
    s32 sel;
    u8 pad14[4];
    s32 timer;
    u32 state;
    u8 pad20[0x10];
    Need need[6];
    Player pl[3];
    Spr *board;
    Spr *host;
    Spr *card;
    Spr *title;
    u8 pad1c0[4];
    u8 *deck;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    u8 pad1d8[0x1e4 - 0x1d8];
    u8 pos;
    u8 left;
    u8 cur;
    u8 menu;
    u8 msg;
    u8 rounds;
    u8 mode;
    u8 pad1eb;
    Spr *quit;
    u8 done;
    u8 ask;
    u8 pad1f2[5];
    s8 names[3][8];
    s8 count;
} Obj;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
} Touch;

typedef struct {
    u8 pad0[6];
    u16 held;
} Keys;

typedef struct {
    u16 keys;
    u8 pad2[0x2e - 0x22];
    u16 x;
    u16 y;
    s8 btn;
    u8 pad13;
    u8 name[0x44 - 0x14];
} Pad;

typedef struct {
    u8 pad0[0x220];
    Pad pads[4];
} NetPads;

typedef struct {
    u8 pad0[0x420];
    u16 keys;
    u8 pad422[0x42e - 0x422];
    u16 x;
    u16 y;
    s8 btn;
    u8 pad433;
    u8 name[4];
} NetOwn;

typedef struct {
    u8 pad0[0x53];
    u8 name[0x479c - 0x53];
    u8 *net;
} Game;

typedef struct {
    void *p;
    u16 h[3];
    u8 b;
    u8 mul;
} Ent;

typedef struct {
    s32 id;
    s32 extra;
} Snd;

typedef struct {
    u8 pad0[4];
    s32 id;
} Scene;

typedef struct {
    u8 pad0[0xda8];
    Scene *cur;
} Mgr;

typedef struct {
    u8 pad0[0xf8];
    s32 snd;
} Audio;

typedef struct {
    u8 pad0[0xa4];
    s32 cur;
} Save;

s32 func_0204f668(Touch *, Box *, s32, s32);
void func_0203c14c(s32, s32);
void func_02051b80(H16);
void func_02051a50(s32, s32, s32);
void func_0203c844(s32, s32, s32, s32, s32);
void func_020840dc(s32, s32, s32, s32);
u8 *func_02052258(s32);
void func_02051338(s32, s32, s32, u8 *, s32);
void func_020c400c(u8 *, u8 *);
s32 func_020c48e4(void);
void func_02051a2c(s32);
u8 *func_02051d90(s32, u8 *);
s32 func_0204cbb4(s32, s32);
void func_ov010_0214fdec(Obj *);
void func_ov010_0214a938(Obj *, s32);
void func_ov010_0214a600(Obj *);
void func_ov010_0214f084(Obj *);
void func_ov010_0214dbcc(Obj *);
u8 *func_02046548(s32, s32, s32);
void func_0204649c(void *);
void func_020d59bc(s32);
void func_ov010_0214a4b0(Obj *);
void func_ov010_0214a300(Obj *);
s32 func_ov010_0214da54(Obj *);
void func_0201661c(Spr *, s32, u16, s32);
void func_ov010_0214fd38(Obj *);
void func_02016708(Spr *, void *);
void func_02050ab4(u8 *);
Spr *func_ov010_0214beb4(Obj *);
void func_02018554(s32, u8 *);
void func_ov010_0214fac4(Obj *, s32);
void func_ov010_0214ae2c(Obj *);
void func_ov010_0214aae0(Obj *);
void func_ov010_02151e28(Obj *, s32);
void func_02048108(Mgr *, s32, s32, s32, s32, s32);
void func_020117f8(s32, s32, s32, s32);
void func_020c9ec0(void);
void func_ov010_0214f618(Obj *);

extern Touch *data_0213d95c;
extern Box data_ov010_02152dd0;
extern Box data_ov010_02152dd8;
extern u8 data_ov010_02152ee0;
extern H16 data_ov010_02152b14;
extern Save data_0213d7b0;
extern Game *data_0213e434;
extern u8 data_0213d7d4[][0x30];
extern Keys *data_02139e8c;
extern const s32 data_ov010_02152d8c;
extern u8 data_ov010_02152ee4;
extern Ent data_ov010_02152d10[];
extern u16 data_ov010_02152b60;
extern Snd data_ov010_02152c78[];
extern u8 data_ov010_02152c24[];
extern Mgr *data_02139fa4;
extern s32 data_027e0000;
extern Audio *data_0213e580;

static inline Pad *PadAt(NetPads *n, s32 i) {
    if (i < 0) {
        i = func_020c48e4();
    }
    return &n->pads[i];
}

static inline s32 Pressed(s32 i) {
    if (data_ov010_02152ee0 == 0 && ((data_02139e8c->held & 0x2f0f) || data_0213d95c->b4)) {
        return 1;
    } else if (data_ov010_02152ee0 != 0 && (PadAt((NetPads *) data_0213e434->net, i)->btn == 1 ||
                                            (PadAt((NetPads *) data_0213e434->net, i)->keys & 0x2f0f))) {
        return 1;
    } else {
        return 0;
    }
}

static inline void ClearBox(Obj *o) {
    func_0203c844(0, o->x, o->y, o->w, o->h);
    func_0203c844(1, o->x, o->y, o->w, o->h);
}

static inline void ShowMsg(s32 id) {
    func_02051a50(3, 0, -1);
    func_02051a2c(0xc);
    func_0203c844(0, 0, 0, 0x20, 2);
    func_02051338(0xa, 0x80, 2, func_02052258(id), 1);
}

static inline s32 IsDone(Spr *s) {
    return (s->flags & 0x400000) ? 1 : 0;
}

static inline s32 AllOut(Obj *o) {
    s32 r = 0;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (!(o->pl[i].flags & 4)) {
            break;
        }
    }
    if (i >= 3) {
        r = 1;
    }
    return r;
}

static inline s32 NeedDone(Obj *o) {
    s32 r = 0;
    s32 n = 0;
    s32 i;
    for (i = 0; i < 6; i++) {
        if (o->need[i].flags & 1) {
            n++;
        }
    }
    if (n >= 3) {
        r = 1;
    }
    return r;
}

static inline s32 Next(s32 i) {
    i++;
    if (i > 2) {
        i = 0;
    }
    return i;
}

static inline void PickName1(Obj *o) {
    s32 ok;
    o->pl[1].flags = 1;
    ok             = 0;
    o->pl[1].name  = 0;
    do {
        o->pl[1].name = 0;
        o->pl[1].name = func_0204cbb4(0, 0x38) + 0x143;
        if (o->pl[1].name != 0x17b) {
            if (!(o->pl[0].flags & 1) || o->pl[0].name != o->pl[1].name) {
                ok = 1;
            }
        }
    } while (ok == 0);
}

static inline void PickName2(Obj *o) {
    s32 ok;
    u32 k;
    u8 *c;
    s32 v;
    o->pl[2].flags = 1;
    ok             = 0;
    o->pl[2].name  = 0;
    do {
        o->pl[2].name = 0;
        o->pl[2].name = func_0204cbb4(0, 0x38) + 0x143;
        v             = o->pl[2].name;
        if (v != 0x17b) {
            for (k = 0, c = (u8 *) o; k < 2; k++) {
                if (!(c[0x15b] & 1) || *(s32 *) (c + 0x150) != v) {
                    ok = 1;
                }
                c += 0x28;
            }
        }
    } while (ok == 0);
}

void func_ov010_02150110(Obj *o) {
    s32 flag;
    s32 cur;
    s32 who;
    u8 i;
    s32 j;

    cur  = o->cur;
    flag = 0;
    if (o->ask == 1) {
        Box yes;
        Box no;
        if (!data_0213d95c->b4) {
            return;
        }
        yes = data_ov010_02152dd0;
        no  = data_ov010_02152dd8;
        if (func_0204f668(data_0213d95c, &yes, 0, 0)) {
            o->ask  = 0;
            o->done = 1;
            return;
        }
        if (func_0204f668(data_0213d95c, &no, 0, 0) == 0) {
            return;
        }
        o->ask = 0;
        o->quit->flags &= ~0x2000000;
        func_0203c14c(0, 0);
        func_0203c14c(1, 0);
        return;
    }
    {
        u8 hit       = o->quit->hit;
        o->quit->hit = 0;
        if (hit) {
            if (data_ov010_02152ee0 == 0) {
                o->ask = 1;
                o->quit->flags |= 0x2000000;
                func_02051b80(data_ov010_02152b14);
                func_02051a50(3, 0, 0);
                func_0203c844(0, 0, 0x20, 0x20, 0x20);
                func_0203c844(1, 0, 0x20, 0x20, 0x20);
                func_020840dc(4, 0x28, 0x18, 6);
                func_02051338(0x25e, 0x80, 0x148, func_02052258(0xa1d), 1);
                func_02051338(0x23e, 0x60, 0x158, func_02052258(0x30), 1);
                func_02051338(0x24e, 0xa0, 0x158, func_02052258(0x31), 1);
                func_0203c14c(0, 0x100);
                func_0203c14c(1, 0x100);
            } else {
                o->done = 1;
            }
        }
    }
    if ((o->mode & 1) && data_ov010_02152ee0 == 0) {
        who = 0;
    } else if (data_ov010_02152ee0 != 0) {
        who = cur;
        func_020c400c(data_0213e434->net + 0x434, data_0213d7d4[data_0213d7b0.cur]);
        ((NetOwn *) data_0213e434->net)->btn = 0;
        if (data_0213d95c->b2) {
            ((NetOwn *) data_0213e434->net)->x   = data_0213d95c->x;
            ((NetOwn *) data_0213e434->net)->y   = data_0213d95c->y;
            ((NetOwn *) data_0213e434->net)->btn = 2;
        }
        if (data_0213d95c->b4) {
            ((NetOwn *) data_0213e434->net)->btn = 1;
        }
        if (data_0213d95c->b5) {
            ((NetOwn *) data_0213e434->net)->btn = 3;
        }
        ((NetOwn *) data_0213e434->net)->keys = data_02139e8c->held;
        for (i = 0; i < o->count; i++) {
            if (o->names[i][0] == 0) {
                for (j = 0; PadAt((NetPads *) data_0213e434->net, i), j < data_ov010_02152d8c; j++) {
                    Pad *p         = PadAt((NetPads *) data_0213e434->net, i);
                    o->names[i][j] = p->name[j];
                }
                o->names[i][j] = 0;
            }
        }
    }
    switch (o->state) {
        case 0: {
            u16 keys = data_02139e8c->held;
            if (keys & 1) {
                ClearBox(o);
                o->state = 1;
            } else if (keys & 0x30) {
                u8 buf0[16];
                u8 buf1[16];
                s32 nw;
                s32 old = o->menu;
                if (keys & 0x20) {
                    if (old > 0) {
                        nw = old - 1;
                    } else {
                        nw = 2;
                    }
                } else {
                    if (old < 2) {
                        nw = old + 1;
                    } else {
                        nw = 0;
                    }
                }
                func_02051a50(3, old == nw ? 3 : 0, -1);
                func_02051a2c(0xc);
                func_02051338(old * 4 + 0x32, old * 0x18 + 0x68, 0x53, func_02051d90(old + 1, buf0), 1);
                func_02051a50(3, 3, -1);
                func_02051a2c(0xc);
                func_02051338(nw * 4 + 0x32, nw * 0x18 + 0x68, 0x53, func_02051d90(nw + 1, buf1), 1);
                o->menu = nw;
            }
            break;
        }
        case 1:
            if ((o->mode & 1) || data_ov010_02152ee0 != 0) {
                if (o->menu == 0) {
                    PickName1(o);
                    PickName2(o);
                } else if (o->menu == 1) {
                    PickName2(o);
                    o->pl[1].name = 0x6df;
                } else {
                    o->pl[1].name = 0x6df;
                    o->pl[2].name = 0x6e0;
                }
                o->pl[0].name = 0x6de;
            } else {
                PickName1(o);
                PickName2(o);
            }
            func_ov010_0214fdec(o);
            if (data_ov010_02152d10[data_ov010_02152ee4].p != 0 && o->menu == 0 && data_ov010_02152ee4 != 0 &&
                data_ov010_02152ee0 == 0) {
                o->state = 2;
                o->next  = 4;
            } else {
                o->state = 4;
            }
            break;
        case 2:
            o->host->attr = (o->host->attr & ~0xc00) | 0x800;
            func_ov010_0214a938(o, o->msg);
            o->state = 3;
            break;
        case 3:
            if (Pressed(0)) {
                o->host->attr &= ~0xc00;
                ClearBox(o);
                o->state = o->next;
            }
            break;
        case 4:
            func_ov010_0214a600(o);
            if (o->pl[cur].flags & 1) {
                o->timer = 0x1e;
            }
            o->state = 5;
            break;
        case 5:
            if (o->pl[cur].flags & 1) {
                if (o->timer-- == 0) {
                    flag = 1;
                }
            } else {
                if (Pressed(who)) {
                    flag = 1;
                }
            }
            if (flag) {
                ClearBox(o);
                if (data_ov010_02152ee4 == 0 && o->menu == 0 && cur == 0 && data_ov010_02152ee0 == 0) {
                    o->state = 2;
                    o->next  = 6;
                } else {
                    o->state = 6;
                }
            }
            break;
        case 6:
            if (o->mode & 4) {
                s32 n;
                o->pl[cur].flags |= 8;
                o->mode &= ~4;
                n = Next(cur);
                if (o->pl[n].flags & 8) {
                    o->state = 7;
                } else {
                    o->cur   = n;
                    o->state = 4;
                }
            } else if (o->pl[cur].flags & 1) {
                func_ov010_0214f084(o);
            } else {
                func_ov010_0214dbcc(o);
            }
            break;
        case 7: {
            u8 *deck;
            u8 *old;
            s32 r;
            u32 last;
            o->cur = Next(cur);
            deck   = func_02046548(o->left, 3, 4);
            for (j = 0; j < o->left; j++) {
                r          = func_0204cbb4(0, o->left - j - 1);
                deck[j]    = o->deck[r];
                last       = o->left - j - 1;
                o->deck[r] = o->deck[last];
            }
            old     = o->deck;
            o->deck = deck;
            func_0204649c(old);
            func_020d59bc(0x263);
            o->timer = 0x1e;
            func_02051b80(data_ov010_02152b14);
            ShowMsg(0x6cd);
            o->state = 8;
            break;
        }
        case 8:
            if (o->timer-- == 0) {
                s32 c            = o->cur;
                s32 n            = Next(c);
                s32 m            = Next(n);
                o->board->who[0] = c;
                o->board->who[1] = n;
                o->board->who[2] = m;
                {
                    Spr *b = o->board;
                    if (b->anim != 1) {
                        b->anim = 1;
                        b->dirty |= 1;
                        b->frame = 0;
                    }
                }
                o->board->flags |= 0x10;
                o->board->count = 0;
                func_02051b80(data_ov010_02152b14);
                ShowMsg(0x6ce);
                o->state = 0x16;
            }
            break;
        case 9:
            func_ov010_0214a4b0(o);
            o->state = 0xa;
            break;
        case 10:
            if (data_ov010_02152ee0 == 0 && ((data_02139e8c->held & 0x2f0f) || data_0213d95c->b4)) {
                ClearBox(o);
                o->state = 0xb;
            } else if (data_ov010_02152ee0 != 0 && (PadAt((NetPads *) data_0213e434->net, 0)->btn == 1 ||
                                                    (PadAt((NetPads *) data_0213e434->net, 0)->keys & 0x2f0f))) {
                ClearBox(o);
                o->state = 0xb;
            }
            break;
        case 11:
            func_ov010_0214a300(o);
            if (o->pl[cur].flags & 1) {
                o->timer = 0x1e;
            }
            o->state = 0xc;
            break;
        case 12: {
            s32 m = cur * 0x28;
            if ((&o->pl[0].flags)[m] & 1) {
                if (o->timer-- == 0) {
                    flag = 1;
                }
            } else if (data_ov010_02152ee0 == 0 && ((data_02139e8c->held & 0x2f0f) || data_0213d95c->b4)) {
                flag = 1;
            } else if (data_ov010_02152ee0 != 0 && (PadAt((NetPads *) data_0213e434->net, who)->btn == 1 ||
                                                    (PadAt((NetPads *) data_0213e434->net, who)->keys & 0x2f0f))) {
                flag = 1;
            }
            if (flag) {
                ClearBox(o);
                o->card->flags |= 0x82;
                if (!(o->mode & 0x10) && data_ov010_02152ee4 == 0 && o->menu == 0 && cur == 0 && data_ov010_02152ee0 == 0) {
                    o->state = 2;
                    o->next  = 0xd;
                    o->msg   = 1;
                    o->mode |= 0x10;
                } else {
                    o->state = 0xd;
                }
                if ((o->mode & 1) && !((&o->pl[0].flags)[m] & 1)) {
                    u8 *h = (u8 *) o + m;
                    for (j = 0; j < 5; j++) {
                        if (h[0x154] != 0xff) {
                            o->pl[cur].cards[j]->flags |= 1;
                            if (h[0x154] < 0x30u) {
                                o->pl[cur].cards[j]->sub->flags |= 1;
                            }
                        }
                        h++;
                    }
                }
            }
            break;
        }
        case 13:
            if (func_ov010_0214da54(o)) {
                func_0201661c(o->need[o->sel].a, data_ov010_02152c78[o->sel].id, data_ov010_02152b60, 0);
                o->need[o->sel].a->flags |= 0x11;
                o->need[o->sel].flags |= 1;
                o->board->sub->flags |= 0x11;
                func_020d59bc(0x25e);
                o->state = 0xe;
                func_020d59bc(0x260);
            } else if ((o->mode & 2) && o->state != 2) {
                o->mode &= ~2;
                o->state = 0xb;
            } else if (AllOut(o) && o->step != 8 && o->state != 2) {
                o->state = 0x14;
                o->timer = 0x1e;
                func_02051b80(data_ov010_02152b14);
                ShowMsg(0x6d3);
                func_ov010_0214fd38(o);
                func_02016708(o->board->sub, data_ov010_02152c24);
                o->board->sub->flags |= 0x200011;
                o->mode |= 8;
            } else if (o->state != 2) {
                if (!(o->pl[cur].flags & 4)) {
                    if (o->pl[cur].flags & 1) {
                        func_ov010_0214f084(o);
                    } else {
                        func_ov010_0214dbcc(o);
                    }
                } else {
                    s32 c = o->cur;
                    u8 *name;
                    s32 n;
                    s32 k;
                    func_02051b80(data_ov010_02152b14);
                    func_02051a50(3, 0, -1);
                    func_02051a2c(0xc);
                    func_0203c844(0, 0, 0, 0x20, 2);
                    if (!(o->pl[c].flags & 1)) {
                        if (o->mode & 1) {
                            name = func_02052258(o->pl[c].name);
                        } else if (data_ov010_02152ee0 != 0) {
                            name = (u8 *) o->names[c];
                        } else {
                            name = data_0213e434->name;
                        }
                    } else {
                        name = func_02052258(o->pl[c].name);
                    }
                    func_02050ab4(name);
                    func_02051338(0xa, 0x80, 2, func_02052258(0x6d1), 1);
                    o->timer = 0x3c;
                    o->state = 0x17;
                    for (k = 0; k < 5; k++) {
                        if ((o->mode & 1) && !(o->pl[cur].flags & 1)) {
                            o->pl[cur].cards[k]->flags &= ~1;
                            o->pl[cur].cards[k]->sub->flags &= ~1;
                        }
                    }
                    n = cur + 1;
                    if (n > 2) {
                        n = 0;
                    }
                    o->mode |= 2;
                    o->cur  = n;
                    o->step = 0;
                }
            }
            break;
        case 14:
            if (IsDone(o->need[o->sel].a)) {
                o->card  = func_ov010_0214beb4(o);
                o->state = 0xf;
            }
            break;
        case 15:
            if (IsDone(o->card)) {
                o->card->flags &= ~0x10;
                o->card->sub->flags &= ~0x10;
                o->need[o->sel].a->flags &= ~1;
                o->need[o->sel].b->flags &= ~1;
                o->need[o->sel].b->sub->flags &= ~1;
                for (j = 0; j < 4; j++) {
                    o->need[o->sel].c[j]->flags &= ~1;
                }
                o->timer = 0x1e;
                o->state = 0x10;
            }
            break;
        case 16:
            if (o->timer-- == 0) {
                u8 buf[16];
                s32 k;
                o->card->flags |= 0x82;
                o->card->sub->flags |= 0x82;
                o->card->sub = 0;
                o->card      = 0;
                func_ov010_0214fd38(o);
                func_02051a50(3, 0xc, 0);
                for (k = 0; k < 3; k++) {
                    func_02018554(o->pl[k].text, func_02051d90(o->pl[k].score, buf));
                }
                o->board->sub->flags &= ~0x11;
                if (NeedDone(o) == 0) {
                    o->state = 0x11;
                } else {
                    o->state = 0x15;
                    o->timer = 0x1e;
                    func_02051b80(data_ov010_02152b14);
                    ShowMsg(0x6d2);
                }
            }
            break;
        case 17: {
            s32 hi;
            s32 k;
            s32 lo;
            lo = o->sel * 8;
            hi = lo + 7;
            for (k = o->pos; k < o->left; k++) {
                if (o->deck[k] >= lo && o->deck[k] <= hi) {
                    do {
                        o->left--;
                    } while (o->deck[o->left] >= lo && o->deck[o->left] <= hi && k < o->left);
                    o->deck[k] = o->deck[o->left];
                }
            }
            func_ov010_0214fac4(o, o->sel);
            o->mode &= ~2;
            if (o->rounds < 3u && data_ov010_02152ee4 == 0 && o->menu == 0 && data_ov010_02152ee0 == 0) {
                o->state = 2;
                o->next  = 9;
                if (o->rounds == 1) {
                    o->msg = 4;
                } else {
                    o->msg = 5;
                }
            } else {
                o->state = 9;
            }
            break;
        }
        case 18:
            if (o->timer-- == 0) {
                o->state = 0x13;
                func_ov010_0214ae2c(o);
                func_ov010_0214aae0(o);
            }
            break;
        case 19:
            if (Pressed(0)) {
                o->done = 1;
                if (o->deck != 0) {
                    func_0204649c(o->deck);
                    o->deck = 0;
                }
            }
            break;
        case 20:
            if (o->timer-- == 0) {
                o->state = 0x15;
                o->timer = 0x1e;
                o->board->sub->flags &= ~0x11;
            }
            break;
        case 21:
            if (o->timer-- == 0) {
                o->state = 0x12;
                o->timer = 5;
                o->host->flags &= ~1;
                o->title->flags &= ~1;
            }
            break;
        case 23:
            if (o->timer-- == 0) {
                o->state = 0xd;
            }
            break;
        case 22:
            break;
    }
    if (data_ov010_02152ee0 != 0) {
        func_ov010_02151e28(o, 0);
    }
    if (o->done) {
        if (data_ov010_02152ee0 == 0) {
            if ((data_02139fa4->cur ? data_02139fa4->cur->id : 0x32) == 2) {
                func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                func_020117f8(data_0213e580->snd, 2, 0, 0);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
            } else {
                func_02048108(data_02139fa4, 5, 1, 0, 0, 0);
            }
        } else {
            func_02048108(data_02139fa4, 0x18, 0, 0, 0, 0);
            func_02048108(data_02139fa4, 0, 1, 0, 0, 0);
        }
        func_020c9ec0();
        return;
    }
    func_ov010_0214f618(o);
}
