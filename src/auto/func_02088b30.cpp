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
extern C16 data_0212292c;
extern C16 data_02122930;
extern u8 data_02122934[];
extern u8 data_0212293c[];
extern u8 data_02122944[];
extern s32 data_0212294c[];
extern u8 data_021333e8[];
extern u8 data_021333a0[];
extern Text *data_02139fa4;
extern Game *data_0213e434;

void func_0203cfb0(s32);
void func_0203cec4(s32);
void func_0203d208(s32, C16);
void func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_02051b80(C16);
void func_02058b3c(Text *);
void func_02050218(void);
Spr *func_0204688c(s32, s32, s32);
void func_02017768(Spr *, u16);
Img *func_0208afe8(s32);
void func_02016708(Spr *, void *);
void func_02017380(Spr *, Fx32, Fx32, Fx32, Fx32);
Spr *func_020170c4(Spr *, s32);
void func_02051a50(s32, s32, s32);
void func_02050630(s32, s32, s32);
void func_0203cc08(s32, s32);
u8 *func_02052258(s32);
s32 func_02051338(s32, s32, s32, u8 *, s32);
void func_0205871c(Text *, s32, s32, s32, s32, u8);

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
    func_0203e23c(bg, id, 0, 0, 0, 0x100, p, q, fl);
}

static inline void ShowZ(s32 bg, s32 id, s32 fl) {
    Show(bg, id, fl);
}

static inline void InitItem(Spr *e, u16 idx, Screen *o) {
    func_02017768(e, idx);
    e->vt    = data_021333e8;
    e->owner = o;
    e->SetPal(idx + 1);
    e->SetPrio(2);
    func_02016708(e, func_0208afe8(data_0212294c[idx]));
    func_02017380(e, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
}

static inline void InitBtn(Spr *e, u16 idx, Screen *o) {
    func_02017768(e, idx);
    e->vt    = data_021333a0;
    e->owner = o;
    e->SetPal(0);
    e->SetPrio(2);
}

static inline void ShowBg(s32 bg, s32 id) {
    ShowZ(bg, id, 0);
}

void func_02088b30(Screen *o) {
    C16 c;
    s32 found;
    s32 i;
    Spr *e;
    Text *g;

    func_0203cfb0(0);
    func_0203cec4(0x1000);
    func_0203d208(3, data_0212292c);
    ShowBg(3, 0x1809);
    c = data_02122930;
    func_0203d208(2, c);
    func_02051b80(c);
    g       = data_02139fa4;
    g->fd90 = 0;
    g->fd94 = 4;
    g->fd98 = 0x12;
    g->fda0 = 0;
    g->fd9c = 0;
    g->fda4 = 1;
    g->fda5 = 0;
    g->f8   = 0;
    func_02058b3c(g);
    func_02050218();
    found = -1;
    for (i = 0; i < 15; i++) {
        if (data_0213e434->ents[data_0212294c[i]].x14 & 1) {
            e = func_0204688c(0x94, 0, 4);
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
    e = func_0204688c(0x74, 0, 4);
    if (e != NULL) {
        e = func_020170c4(e, 0);
    }
    o->x60 = e;
    o->x60->SetPal(0);
    o->x60->SetPrio(1);
    func_02016708(o->x60, data_02122934);

    e = func_0204688c(0x94, 0, 4);
    if (e != NULL) {
        InitBtn(e, 1, o);
    }
    o->x64 = e;
    func_02016708(e, data_0212293c);
    e->pos = Pos(0xc1000, 0x10000);
    func_02017380(e, Fx32(0), Fx32(0), Fx32(0x20000), Fx32(0x20000));

    e = func_0204688c(0x94, 0, 4);
    if (e != NULL) {
        InitBtn(e, 2, o);
    }
    o->x68 = e;
    func_02016708(e, data_02122944);
    e->pos = Pos(0x1d000, 0x25000);
    func_02017380(e, Fx32(0), Fx32(0), Fx32(0x9c000), Fx32(0x18000));

    func_02051a50(3, 0, 0);
    func_02050630(0x20, 0, 0);
    o->x70 = 0;
    if (found >= 0) {
        func_0203cc08(2, 0);
        func_02051338(1, 0x6b, 0x13, func_02052258(func_0208afe8(data_0212294c[found])->f8), 1);
        o->x6c      = found;
        o->x60->pos = o->list[found]->pos;
    } else {
        func_0203cc08(2, 0);
        func_0205871c(data_02139fa4, 0x986, -1, 0, 3, 1);
        o->x60->Hide();
        o->x68->Hide();
        o->x64->Hide();
    }
}
}
