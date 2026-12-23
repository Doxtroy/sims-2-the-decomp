/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Pos {
    Fx32 x;
    Fx32 y;
    Pos() {}
    Pos(s32 a, s32 b) :
        x(a),
        y(b) {}
    Pos &operator=(const Pos &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Screen;

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x14 - 8];
    u32 attr;
    u8 pad18[0x50 - 0x18];
    Pos pos;
    u8 pad58[0x90 - 0x58];
    Screen *owner;

    void SetPal(s32 p) {
        attr = (attr & ~0xf000) | ((p & 0xf) << 12);
    }
    void SetPrio(s32 p) {
        attr = (attr & ~0xc00) | ((p & 3) << 10);
    }
    void Hide() {
        flags &= ~1;
    }
};

struct Ent {
    u8 pad0[0x14];
    u32 x14;
    u8 pad18[0x2c - 0x18];
};

struct Game {
    u8 pad0[0x21dc];
    Ent ents[24];
};

struct Text {
    u8 pad0[8];
    s32 f8;
    u8 padc[0xd90 - 0xc];
    s32 fd90;
    s32 fd94;
    s32 fd98;
    s32 fd9c;
    s32 fda0;
    u8 fda4;
    u8 fda5;
};

struct Img {
    u8 pad0[8];
    u16 f8;
};

struct Screen {
    u8 pad0[0x24];
    Spr *list[15];
    Spr *x60;
    Spr *x64;
    Spr *x68;
    s32 x6c;
    s32 x70;
};

extern "C" {
extern C16 data_021227f0;
extern C16 data_021227f4;
extern u8 data_021227f8[];
extern u8 data_02122800[];
extern u8 data_02122808[];
extern s32 data_02122810[];
extern u8 data_021332a8[];
extern u8 data_02133260[];
extern Text *data_02139e64;
extern Game *data_0213e2f4;

void func_0203cf38(s32);
void func_0203ce4c(s32);
void func_0203d190(s32, C16);
void func_0203e1c4(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_02051b08(C16);
void func_02058ac4(Text *);
void func_020501a0(void);
Spr *func_02046814(s32, s32, s32);
void func_02017768(Spr *, u16);
Img *func_0208af70(s32);
void func_02016708(Spr *, void *);
void func_02017380(Spr *, Fx32, Fx32, Fx32, Fx32);
Spr *func_020170c4(Spr *, s32);
void func_020519d8(s32, s32, s32);
void func_020505b8(s32, s32, s32);
void func_0203cb90(s32, s32);
u8 *func_020521e0(s32);
s32 func_020512c0(s32, s32, s32, u8 *, s32);
void func_020586a4(Text *, s32, s32, s32, s32, u8);

static inline void Show(s32 bg, s32 id, s32 fl) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e1c4(bg, id, 0, 0, 0, 0x100, p, q, fl);
}

static inline void ShowZ(s32 bg, s32 id, s32 fl) {
    Show(bg, id, fl);
}

static inline void InitItem(Spr *e, u16 idx, Screen *o) {
    func_02017768(e, idx);
    e->vt    = data_021332a8;
    e->owner = o;
    e->SetPal(idx + 1);
    e->SetPrio(2);
    func_02016708(e, func_0208af70(data_02122810[idx]));
    func_02017380(e, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
}

static inline void InitBtn(Spr *e, u16 idx, Screen *o) {
    func_02017768(e, idx);
    e->vt    = data_02133260;
    e->owner = o;
    e->SetPal(0);
    e->SetPrio(2);
}

static inline void ShowBg(s32 bg, s32 id) {
    ShowZ(bg, id, 0);
}

void func_02088ab8(Screen *o) {
    C16 c;
    s32 found;
    s32 i;
    Spr *e;
    Text *g;

    func_0203cf38(0);
    func_0203ce4c(0x1000);
    func_0203d190(3, data_021227f0);
    ShowBg(3, 0x1809);
    c = data_021227f4;
    func_0203d190(2, c);
    func_02051b08(c);
    g       = data_02139e64;
    g->fd90 = 0;
    g->fd94 = 4;
    g->fd98 = 0x12;
    g->fda0 = 0;
    g->fd9c = 0;
    g->fda4 = 1;
    g->fda5 = 0;
    g->f8   = 0;
    func_02058ac4(g);
    func_020501a0();
    found = -1;
    for (i = 0; i < 15; i++) {
        if (data_0213e2f4->ents[data_02122810[i]].x14 & 1) {
            e = func_02046814(0x94, 0, 4);
            if (e != NULL) {
                InitItem(e, i, o);
            }
            o->list[i]      = e;
            o->list[i]->pos = Pos(((i % 5) * 0x29 + 0x2d) << 12, ((i / 5) * 0x27 + 0x50) << 12);
            if (found < 0) {
                found = i;
            }
        } else {
            o->list[i] = 0;
        }
    }
    e = func_02046814(0x74, 0, 4);
    if (e != NULL) {
        e = func_020170c4(e, 0);
    }
    o->x60 = e;
    o->x60->SetPal(0);
    o->x60->SetPrio(1);
    func_02016708(o->x60, data_021227f8);

    e = func_02046814(0x94, 0, 4);
    if (e != NULL) {
        InitBtn(e, 1, o);
    }
    o->x64 = e;
    func_02016708(e, data_02122800);
    e->pos = Pos(0xc1000, 0x10000);
    func_02017380(e, Fx32(0), Fx32(0), Fx32(0x20000), Fx32(0x20000));

    e = func_02046814(0x94, 0, 4);
    if (e != NULL) {
        InitBtn(e, 2, o);
    }
    o->x68 = e;
    func_02016708(e, data_02122808);
    e->pos = Pos(0x1d000, 0x25000);
    func_02017380(e, Fx32(0), Fx32(0), Fx32(0x9c000), Fx32(0x18000));

    func_020519d8(3, 0, 0);
    func_020505b8(0x20, 0, 0);
    o->x70 = 0;
    if (found >= 0) {
        func_0203cb90(2, 0);
        func_020512c0(1, 0x6b, 0x13, func_020521e0(func_0208af70(data_02122810[found])->f8), 1);
        o->x6c      = found;
        o->x60->pos = o->list[found]->pos;
    } else {
        func_0203cb90(2, 0);
        func_020586a4(data_02139e64, 0x986, -1, 0, 3, 1);
        o->x60->Hide();
        o->x68->Hide();
        o->x64->Hide();
    }
}
}
