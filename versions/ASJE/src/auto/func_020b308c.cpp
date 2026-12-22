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

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

typedef struct {
    u8 frame;
    u8 timer;
    u8 id;
    u8 active;
} Anim;

struct Sub20 {
    u8 pad[0xa];
    u16 fa;
};

struct Ctx {
    u8 pad[0x20];
    Sub20 *f20;
};

struct G {
    Ctx *f0;
    Anim a[3];
    u8 f10;
    u8 f11;
    u8 f12;
};

struct Ent {
    u8 f0;
    u8 pad[0x2b];
};

struct Big {
    u8 pad[0x2140];
    u8 tbl[0xb6];
    Ent ents[1];
};

struct P {
    u8 pad[0xc];
    Ctx *fc;
    u8 pad10[0x24 - 0x10];
    Spr **objs;
    u8 pad28[4];
    void *txt[3];
    void *f38;
};

typedef u16 Pal[16];

struct Def {
    u8 b[8];
};

extern "C" {
extern G *data_0213e5cc;
extern C16 data_02125e20;
extern Big *data_0213e2f4;
extern u8 data_02125e24[];
extern u8 data_02125e28[][2];
extern u8 data_02125e30[][2];
extern Def data_02125e38;
extern Def data_02125e40;
extern Def data_02125e48;
extern Def data_02125e50;
extern C16 data_02125e58[];
extern u16 data_02125e78[];
extern u16 data_02125e98[][5];
extern Def data_02125eb8[];
extern s32 data_027e0000;
extern u8 data_02134ea8[];

G *func_02046814(s32, s32, s32);
void func_0204630c(void *, s32, s32);
void func_0203cf38(s32);
void func_0203ce4c(s32);
void func_0203d190(s32, C16);
void func_0203cb90(s32, s32);
void func_0203e1c4(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_0204eec4(s32, s32);
void func_0204ee78(s32, s32);
void func_02050704(s32, s32, s32, s32, s32);
void func_020519d8(s32, s32, s32);
void func_02046870(Spr ***, Def *, s32);
void func_02049a88(Spr *, s32);
void func_020168a4(Spr *, s32);
void func_02049b90(s32, u16 *);
s32 func_020521e0(s32);
void *func_02018578(s32 *);
void func_02018520(void *, s32, s32);
void func_0203de24(C16, u16, u16, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_0203d0e4(s32, C16);
void func_0203f0cc(s32, s32, s32);
s32 func_02044560(s32);
void *func_0203f840(void *, u16 *, s32, void *, Fx32);

static inline void Show(s32 bg, s32 id) {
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
    func_0203e1c4(bg, id, 0, 0, 0, 0x100, p, q, 0);
}

static inline void Play2(s32 i, s32 fl, U16Pair ha) {
    U8Quad hb;
    u8 *pb;
    pb    = (u8 *) &hb;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    func_0203de24(data_02125e58[data_0213e5cc->f10], data_02125e98[i][0], 1, 0, 0, 0, 0, ha, hb, fl | 1);
}

static inline void Play(s32 i, s32 fl) {
    U16Pair ha;
    ha.a = 0;
    ha.b = 0;
    Play2(i, fl, ha);
}

static inline void Show2(s32 bg, s32 id) {
    Show(bg, id);
}

void func_020b308c(P *p) {
    s32 i;
    s32 idx;
    s32 x;
    s32 y;
    s32 t;
    Anim *a;
    s32 fl;
    u8 v;
    void *r;
    s32 j3, j6, j9, j12, pal;
    u8 s;

    data_0213e5cc = (G *) func_02046814(0x14, 3, 4);
    func_0204630c(data_0213e5cc, 0, 0x14);
    data_0213e5cc->f0 = p->fc;
    func_0203cf38(0);
    func_0203ce4c(0x1000);
    func_0203d190(3, data_02125e20);
    func_0203cb90(3, 0);
    Show2(3, 0x88c);
    func_0204eec4(8, 0x20);
    func_0204ee78(6, 0);
    data_0213e5cc->f10 = 3;
    idx                = data_0213e2f4->ents[data_0213e5cc->f0->f20->fa].f0;
    if (idx > 4) {
        idx = 0;
    }
    data_0213e5cc->f11 = data_0213e2f4->tbl[idx];
    data_0213e5cc->f12 = 0xff;
    func_02050704(0x20, 0x2e, 0x2e, 0x2e, 1);
    func_020519d8(3, 0, 0);
    for (i = 0; i < 3; i++) {
        a = &data_0213e5cc->a[i];
        func_0203d190(i, data_02125e58[i]);
        func_0203cb90(i, 0);
        a->id = i;
        func_02046870(&p->objs, &data_02125e40, i);
        func_02049a88(p->objs[i], 1);
        func_020168a4(p->objs[i], 3);
        x             = data_02125e30[i][0] << 12;
        p->objs[i]->x = Fx32(x);
        y             = data_02125e30[i][1] << 12;
        p->objs[i]->y = Fx32(y);
        j3            = i + 3;
        func_02046870(&p->objs, &data_02125e48, j3);
        func_02049a88(p->objs[j3], 2);
        func_020168a4(p->objs[j3], 2);
        p->objs[j3]->x = Fx32(x);
        p->objs[j3]->y = Fx32(y);
        j6             = i + 6;
        func_02046870(&p->objs, &data_02125e50, j6);
        func_02049a88(p->objs[j6], 3);
        func_020168a4(p->objs[j6], 1);
        p->objs[j6]->x = Fx32(x);
        p->objs[j6]->y = Fx32(y);
        p->objs[j6]->f4 &= ~1;
        j9 = i + 9;
        func_02046870(&p->objs, &data_02125eb8[idx * 3 + i], j9);
        pal = i + 6;
        func_02049b90(pal, &data_02125e78[idx * 3 + i]);
        func_02049a88(p->objs[j9], pal);
        func_020168a4(p->objs[j9], 0);
        p->objs[j9]->x = Fx32(x);
        p->objs[j9]->y = Fx32(y);
        j12            = i + 12;
        func_02046870(&p->objs, &data_02125e38, j12);
        func_02049a88(p->objs[j12], 5);
        func_020168a4(p->objs[j12], 1);
        p->objs[j12]->x = Fx32(data_02125e28[i][0] << 12);
        v               = data_02125e28[i][1];
        p->objs[j12]->y = Fx32(v << 12);
        t               = func_020521e0(0x7b7 + idx * 3 + i);
        p->txt[i]       = func_02018578(&t);
        func_02018520(p->txt[i], data_02125e24[i], v);
        if (i == 2) {
            fl = 0x200;
        } else {
            fl = 0;
        }
        Play(i, fl);
        func_0203d0e4(i, data_02125e58[data_0213e5cc->f10]);
        s                      = data_0213e5cc->a[i].id;
        data_0213e5cc->a[i].id = data_0213e5cc->f10;
        data_0213e5cc->f10     = s;
    }
    func_0203f0cc(0x3ee, 0x10, 0x10);
    func_0203f0cc(0x3f7, 0x20, 0x10);
    func_0203f0cc(0x3e8, 0x30, 0x10);
    func_0203f0cc(0x1eba, 0x50, 0x10);
    r = func_02046814(0x18, 3, 4);
    if (r != 0) {
        r = func_0203f840(r, &((Pal *) (0x5000200 + (data_027e0000 << 10)))[4][1], func_02044560(0x3f8) + 2, data_02134ea8,
                          Fx32(0));
    }
    p->f38 = r;
}
}
