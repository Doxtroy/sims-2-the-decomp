/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
struct U16Pair {
    u16 a, b;
    U16Pair() {
        u16 *p = (u16 *) this;
        p[0]   = 0;
        p[1]   = 0;
    }
};
struct U8Quad {
    u8 a, b, c, d;
    U8Quad() {
        u8 *p = (u8 *) this;
        p[0]  = 0;
        p[1]  = 0;
        p[2]  = 0;
        p[3]  = 0;
    }
};

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    s32 ToInt() const {
        return v >> 12;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &a, const Fx32 &b) :
        x(a),
        y(b) {}
    Vec2(const Vec2 &b) {
        *this = b;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator+(const Vec2 &b) const {
        return Vec2(x + b.x, y + b.y);
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Vec2 &operator-=(const Vec2 &b) {
        *this = *this - b;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &a, const Fx32 &b, const Fx32 &c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
};

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
};

struct Obj;

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x14 - 8];
    u32 attr;
    u8 pad18[0x50 - 0x18];
    Vec2 pos;
    u8 pad58[0x74 - 0x58];

    void SetPal(s32 p) {
        attr = (attr & ~0xf000) | ((p & 0xf) << 12);
    }
    void SetPrio(s32 p) {
        attr = (attr & ~0xc00) | ((p & 3) << 10);
    }
    void Show() {
        flags |= 1;
    }
    void Hide() {
        flags &= ~1;
    }
};

struct Btn : Spr {
    u8 pad74[0x90 - 0x74];
    Obj *owner;
    u8 f94;
};

struct AnimBtn : Spr {
    u8 pad74[0x90 - 0x74];
    void *anim;
    s32 f94;
    s32 f98;
    u8 f9c;
    u8 f9d;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 v);
};

struct Icon;

/* Second sprite inside an Icon */
struct SubSpr {
    void *vt;
    u8 pad4[0x14 - 4];
    u32 attr;
    u8 pad18[0x74 - 0x18];
    Icon *parent;
    u8 pad78[0x98 - 0x78];

    void SetPal(s32 p) {
        attr = (attr & ~0xf000) | ((p & 0xf) << 12);
    }
};

struct Icon {
    void *vt;
    u8 pad4[0x90 - 4];
    SubSpr sub;
    Obj *owner;
    u8 pad12c[0x13c - 0x12c];
    s32 f13c;
    s32 f140;
    s32 f144;
    s32 f148;
    u8 pad14c[0x169 - 0x14c];
    u8 stock;
    u8 f16a;
    u8 f16b;
    u8 pad16c[0x170 - 0x16c];
    u8 sel;
};

struct ModelSet {
    u8 pad0[0xe];
    u16 ofs;
};

struct Thing {
    u8 pad0[0xc];
    u16 type;
    u8 pade[0x78 - 0xe];
    Fx32 x;
    Fx32 y;
    Fx32 z;
    u8 pad84[0x1a8 - 0x84];
    ModelSet *model;
};

struct Node {
    Thing *obj;
    Node *next;
};

struct List {
    u8 pad[0x34];
};

struct Tile {
    s16 x, y, z;
};

struct World {
    u8 pad0[0xf4];
    s32 lot;
    Thing *player;
    void *fc;
};

struct Map {
    u8 pad0[4];
    Fx32 x;
    Fx32 z;
    u8 padc[0x10 - 0xc];
    u16 w;
    u16 h;
    u8 n;
};

struct Bg {
    u8 pad0[0x28];
    void *tiles;
    s32 f2c;
    s32 f30;
    u8 pad34[0x80 - 0x34];
    Vec2 scroll;
    s32 f88;
    s32 f8c;
    u8 pad90[0x95 - 0x90];
    u8 f95;

    void SetTiles(void *t, s32 w, s32 h) {
        tiles = t;
        f30   = w;
        f2c   = h;
        f95   = 1;
    }
    void SetScroll(Fx32 x, Fx32 y) {
        f8c    = 0;
        scroll = Vec2(x, y);
    }
};

struct Entry {
    u8 pad[0x54];
    s32 cnt;
};

struct Inv {
    Entry e[8];
    u8 pad2c0[0x2e0 - 0x2c0];
    s32 cur;
    Thing *things[22];

    u8 Count() {
        return e[cur].cnt;
    }
};

struct Save {
    u8 pad[0x21e0];
    u8 f21d8;
    u8 pad21d9[0x41f8 - 0x21d9];
    Inv inv;
};

struct Obj {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    u8 pad10[0x24 - 0x10];
    s32 lot;
    u16 pal[16];
    Vec2 pos;
    Vec2 prev;
    u8 f58;
    u8 f59;
    u8 f5a;
    u8 f5b;
    s32 state;
    s32 f60;
    s32 f64;
    Fx32 f68;
    s32 mode;
    s32 pos0[3];
    s32 dpos[3];
    s32 rot0[3];
    s32 drot[3];
    Fx32 angle;
    u8 pada4[0xc4 - 0xa4];
    s32 fc4;
    s32 fc8;
    Icon *a[6];
    Icon *b[14];
    u8 pad11c[0x120 - 0x11c];
    Btn *f120;
    Spr *spr[6];
    Bg *bg;
    Map *map;
    void *tiles;

    void SetBg(Vec2 p) {
        bg->SetScroll(p.x - Fx32(0x28000), p.y - Fx32(0x18000));
    }
    void ResetAngle() {
        angle = Fx32(0);
    }
};

struct TileIds {
    u16 map;
    u16 tiles;
};

struct Cam;

extern "C" {
void func_020bb040(Cam *);
}

struct Cam {
    u8 pad0[0x264];
    s32 state;
    s32 prev;

    void SetState(s32 s) {
        prev  = state;
        state = s;
        func_020bb040(this);
    }
};

extern "C" {
extern s32 data_027e0000;
extern List data_027e0014[];
extern World *data_0213e0a8;
extern s32 data_027e1114;
extern s32 data_027e1104;
extern Cam data_02139a94;
extern Save *data_0213df5c;
extern const u16 data_02127280[];
extern const TileIds data_02127298[];
extern const u16 data_02127274[];
extern C16 data_02127268;
extern C16 data_0212726c;
extern C16 data_02127270;
extern u8 data_02134cdc[];
extern u8 data_02134cb0[];
extern u8 data_02134c78[];
extern u8 data_021272cc[];
extern u8 data_021272ec[];
extern u8 data_0212730c[];
extern u8 data_0212732c[];
extern u8 data_021273b8[];
extern u8 data_02134d08[];
extern u8 data_021273c0[];
extern u8 data_0212faf8[];
extern u8 data_021273d0[];
extern u8 data_021273e0[];
extern u8 data_021273e8[];

void func_0203cfe4(s32);
s32 func_02073f74(s32);
Map *func_020445ec(u16);
void *func_020445b4(u16);
void func_0203d23c(s32, C16);
void func_0203e270(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_0203ca28(s32, s32, s32);
void *func_020468a0(s32, s32, s32);
Bg *func_0204f490(Bg *, C16, s32, s32, u8, s32, s32);
void func_02017760(void *, u16);
void func_02017164(SubSpr *, u16);
void func_02017378(void *, Fx32, Fx32, Fx32, Fx32);
void func_0203f220(void *, s32, s32);
void func_020c02e4(Icon *);
void func_0203f0c4(void *, s32, s32);
Spr *func_020170bc(Spr *, s32);
void func_02016700(void *, void *);
void func_020165b4(void *, u8);
void func_02051dbc(C16);
void func_0203cc3c(s32, s32);
void func_02050718(s32, s32, s32, s32, s32);
void func_02051b54(s32, s32, s32);
void func_02050b1c(s32, s32, s32);
u8 *func_020524a8(u16);
s32 func_0205134c(s32, s32, s32, u8 *, s32);
Node *func_02045630(void *);
Vec3 func_020c28f8(Obj *, const Vec2 &);
s32 *func_020c1130(void *);
s32 *func_020c1128(void *);
void func_02085e88(void *, const void *);
void func_020c10f8(void *, const void *);
Vec3 func_020b2814(const Vec3 &, const Vec3 &);
Rot func_020c10a8(const Rot &, const Rot &);
void func_020c0a44(Obj *);
void func_020f08a8(void *, s32, s32);
Tile **func_02084724(void *, s32);
}

static inline void Flip() {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

/* The nesting depth of these wrappers decides where the zeroed pair and quad sit in the stack frame. */
static inline void ShowMap1(Obj *o) {
    func_0203e270(1, data_02127298[o->lot].map, 1, 0, 0, 0, U16Pair(), U8Quad(), 3);
}
static inline void ShowTop1() {
    func_0203e270(0, 0x1a10, 0, 0, 0, 0x100, U16Pair(), U8Quad(), 0);
}
static inline void ShowMap2(Obj *o) {
    ShowMap1(o);
}
static inline void ShowTop2() {
    ShowTop1();
}
static inline void ShowMap3(Obj *o) {
    ShowMap2(o);
}
static inline void ShowTop3() {
    ShowTop2();
}
static inline void ShowMap4(Obj *o) {
    ShowMap3(o);
}
static inline void ShowTop4() {
    ShowTop3();
}
static inline void ShowMap5(Obj *o) {
    ShowMap4(o);
}
static inline void ShowTop5() {
    ShowTop4();
}
static inline void ShowMap6(Obj *o) {
    ShowMap5(o);
}
static inline void ShowTop6() {
    ShowTop5();
}

static inline void InitView(Btn *e, u16 idx, Obj *o) {
    func_02017760(e, idx);
    e->vt    = data_02134cdc;
    e->owner = o;
    e->Hide();
    e->pos = Vec2(Fx32(0x28000), Fx32(0x18000));
    func_02017378(e, Fx32(0), Fx32(0), Fx32(0xb0000), Fx32(0x7c000));
}

static inline void InitIcon(Icon *e, u8 idx, Obj *o, u8 stock) {
    func_02017760(e, idx);
    e->vt     = data_02134cb0;
    SubSpr *s = &e->sub;
    func_02017164(s, idx);
    e->sub.vt = data_02134c78;
    s->parent = e;
    e->owner  = o;
    e->f13c   = 0;
    e->f140   = 0;
    e->f144   = 0;
    e->f148   = 0;
    e->stock  = stock;
    e->f16a   = 0;
    e->f16b   = 0;
    e->sel    = 0;
    func_020c02e4(e);
    e->sub.SetPal(9);
}

static inline void InitBtn(Btn *e, u16 idx, Obj *o) {
    func_02017760(e, idx);
    e->vt    = data_02134d08;
    e->owner = o;
    e->f94   = 0;
}

static inline void InitAnim(AnimBtn *e, void *anim, s32 n) {
    func_02017760(e, 0);
    e->vt   = data_0212faf8;
    e->anim = anim;
    e->f94  = n;
    e->f98  = 0;
    e->f9c  = 1;
    e->f9d  = 0;
    ((VA *) e)->f9(e->f9d);
}

static inline void SetModelAlpha(ModelSet *m) {
    func_020f08a8((u8 *) m + *(s32 *) ((u8 *) m + m->ofs + 0xc), 0, 0x1f0000);
}

static inline Obj *Start(Obj *o, const Vec3 &to, const Rot &rot) {
    func_02085e88(o->pos0, func_020c1130(&data_02139a94));
    func_02085e88(o->dpos, &func_020b2814(to, *(Vec3 *) o->pos0));
    func_020c10f8(o->rot0, func_020c1128(&data_02139a94));
    func_020c10f8(o->drot, &func_020c10a8(rot, *(Rot *) o->rot0));
    return o;
}

/* Sets up the scrolling lot view: backgrounds, icons, buttons, start position (f8 == 2: centred on the selected
   object, f8 == 1: on the player) and the camera transition */
extern "C" void func_020c29a0(Obj *o) {
    C16 c;
    C16 c2;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    func_0203cfe4(0);
    o->lot = func_02073f74(data_0213e0a8->lot);
    o->map = func_020445ec(data_02127280[o->lot]);
    c.v    = data_02127268.v;
    func_0203d23c(1, data_02127268);
    ShowMap6(o);
    func_0203ca28(1, 0, 0);
    o->pal[0]          = data_02127274[0];
    o->pal[1]          = data_02127274[1];
    o->pal[2]          = data_02127274[2];
    *(u16 *) 0x5000400 = data_02127274[0];
    for (i = 0; i < o->map->n; i++) {
        o->pal[(u32) (i + 3)] = data_02127274[3];
    }
    o->tiles = func_020445b4(data_02127298[o->lot].tiles);
    {
        Bg *bg = (Bg *) func_020468a0(0x98, 3, 4);
        if (bg != NULL) {
            bg = func_0204f490(bg, c, 1, 0, 0, 1, 0);
        }
        o->bg = bg;
    }
    o->bg->SetTiles(o->tiles, o->map->w >> 3, o->map->h >> 3);
    o->pos = Vec2(Fx32(0), Fx32(0));
    o->f58 = 0;
    {
        Btn *e = (Btn *) func_020468a0(0x94, 0, 4);
        if (e != NULL) {
            InitView(e, 0, o);
        }
        o->f120 = e;
    }
    func_0203d23c(0, data_02127270);
    ShowTop6();
    func_0203f220(o->pal, 0xf0, 0x10);
    o->state = 0;
    o->f60   = 0;
    o->f64   = 0x10;
    o->f68   = Fx32(0);
    for (j = 0; j < 6; j++) {
        Icon *e = (Icon *) func_020468a0(0x174, 0, 4);
        if (e != NULL) {
            InitIcon(e, j, o, 1);
        }
        o->a[j] = e;
    }
    for (k = 0; k < 14; k++) {
        Icon *e = (Icon *) func_020468a0(0x174, 0, 4);
        if (e != NULL) {
            InitIcon(e, k, o, 0);
        }
        o->b[k] = e;
    }
    func_0203f0c4(data_021272cc, 0x90, 0x10);
    func_0203f0c4(data_021272ec, 0xa0, 0x10);
    func_0203f0c4(data_0212730c, 0xb0, 0x10);
    func_0203f0c4(data_0212732c, 0xc0, 0x10);
    {
        Spr *s = (Spr *) func_020468a0(0x74, 0, 4);
        if (s != NULL) {
            s = func_020170bc(s, 0);
        }
        o->spr[0] = s;
    }
    o->spr[0]->SetPal(8);
    o->spr[0]->SetPrio(0);
    func_02016700(o->spr[0], data_021273b8);
    o->spr[0]->Hide();
    o->f5a = 0;
    {
        Btn *e = (Btn *) func_020468a0(0x98, 0, 4);
        if (e != NULL) {
            InitBtn(e, 0, o);
        }
        o->spr[1] = e;
        e->SetPal(13);
        e->SetPrio(1);
        e->pos = Vec2(Fx32(0xea000), Fx32(0x58000));
        func_02016700(e, data_021273c0);
        func_02017378(e, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
        e->f94 = 0;
        e->Show();
    }
    {
        AnimBtn *e = (AnimBtn *) func_020468a0(0xa0, 0, 4);
        if (e != NULL) {
            InitAnim(e, data_021273d0, 13);
        }
        o->spr[2] = e;
        e->pos    = Vec2(Fx32(0xeb000), Fx32(0x12000));
        e->SetPrio(1);
        func_02017378(e, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
        e->Show();
    }
    for (m = 3; m <= 4; m++) {
        Spr *s = (Spr *) func_020468a0(0x74, 0, 4);
        if (s != NULL) {
            s = func_020170bc(s, 0);
        }
        o->spr[m] = s;
        o->spr[m]->SetPal(15);
        o->spr[m]->SetPrio(1);
        func_02016700(o->spr[m], data_021273e0);
        o->spr[m]->Show();
    }
    o->spr[3]->pos = Vec2(Fx32(0x4000), Fx32(0x4c000));
    func_020165b4(o->spr[3], data_0213df5c->inv.Count());
    o->spr[4]->pos = Vec2(Fx32(0x4000), Fx32(0x6c000));
    func_020165b4(o->spr[4], 14);
    {
        Spr *s = (Spr *) func_020468a0(0x74, 0, 4);
        if (s != NULL) {
            s = func_020170bc(s, 0);
        }
        o->spr[5] = s;
    }
    o->spr[5]->SetPal(15);
    o->spr[5]->SetPrio(1);
    func_02016700(o->spr[5], data_021273e8);
    o->spr[5]->pos = Vec2(Fx32(0x13000), Fx32(0x3a000));

    c2 = data_0212726c;
    func_0203d23c(2, c2);
    func_02051dbc(c2);
    func_0203ca28(2, 0, 0);
    func_0203cc3c(2, 0);
    func_02050718(0x20, 0x21, 6, 5, 0);
    func_02050718(0x20, 0x21, 6, 5, 1);
    func_02051b54(3, 0, 0);
    {
        s32 lot = data_0213e0a8->lot;
        func_02050b1c(6, 1, 0x18);
        func_02050b1c(6, 2, 0x18);
        func_0205134c(1, 0x80, 8, func_020524a8(lot + 0x43), 1);
    }

    i      = 0;
    o->f59 = 0;
    o->f5b = 0;
    if (o->f8 == 2) {
        Inv *inv = &data_0213df5c->inv;
        s32 n    = inv->e[o->lot].cnt;
        Thing *t = (Thing *) o->fc;
        for (; i < n; i++) {
            if (inv->things[i] == t) {
                break;
            }
        }
        o->pos.x = (t->x - o->map->x) * Fx32(0x2000);
        o->pos.y = (t->z - o->map->z) * Fx32(0x2000);
        o->pos -= Vec2(Fx32(0x58000), Fx32(0x3e000));
        if (o->pos.x < Fx32(0)) {
            o->pos.x = Fx32(0);
        } else if (o->pos.x + Fx32(0xb0000) >= Fx32(o->map->w << 12)) {
            o->pos.x = Fx32((o->map->w - 0xb0) << 12);
        }
        if (o->pos.y < Fx32(0)) {
            o->pos.y = Fx32(0);
        } else if (o->pos.y + Fx32(0x7c000) >= Fx32(o->map->h << 12)) {
            o->pos.y = Fx32((o->map->h - 0x7c) << 12);
        }
        o->b[i]->sel = 1;
        ((VA *) o->b[i])->f5();
        ((VA *) o->b[i])->f7();
    } else if (o->f8 == 1) {
        Thing *t = data_0213e0a8->player;
        o->pos.x = (t->x - o->map->x) * Fx32(0x2000);
        o->pos.y = (t->z - o->map->z) * Fx32(0x2000);
        o->pos -= Vec2(Fx32(0x58000), Fx32(0x3e000));
        if (o->pos.x < Fx32(0)) {
            o->pos.x = Fx32(0);
        } else if (o->pos.x + Fx32(0xb0000) >= Fx32(o->map->w << 12)) {
            o->pos.x = Fx32((o->map->w - 0xb0) << 12);
        }
        if (o->pos.y < Fx32(0)) {
            o->pos.y = Fx32(0);
        } else if (o->pos.y + Fx32(0x7c000) >= Fx32(o->map->h << 12)) {
            o->pos.y = Fx32((o->map->h - 0x7c) << 12);
        }
        ((VA *) o->a[o->fc])->f5();
        ((VA *) o->a[o->fc])->f7();
    }
    o->SetBg(o->pos);
    o->mode = data_02139a94.state;
    (void) Start(o, func_020c28f8(o, o->pos + Vec2(Fx32(0x58000), Fx32(0x3e000))) + Vec3(Fx32(0), Fx32(0x80000), Fx32(0)),
                 Rot(-data_027e1114, data_027e1104, data_027e1104));
    data_02139a94.SetState(1);
    func_020c0a44(o);
    o->ResetAngle();

    Flip();
    for (Node *n = func_02045630(&data_027e0014[data_027e0000]); n != 0; n = n->next) {
        if (n->obj->type == 2) {
            SetModelAlpha(n->obj->model);
        }
    }
    SetModelAlpha(data_0213e0a8->player->model);
    Flip();
    {
        Tile *t = *func_02084724(data_0213e0a8->fc, 0);
        Fx32 x(t->x << 12);
        Fx32 z(t->z << 12);
        o->fc4 = (x - o->map->x).ToInt() / 2;
        o->fc8 = (z - o->map->z).ToInt() / 2;
    }
    data_0213df5c->f21d8 = 0;
}
