/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef unsigned long size_t;

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[16];
} T32;
typedef struct {
    s32 a, b, c;
} S12;
typedef struct {
    u8 op;
    u8 arg;
} Cmd;

typedef struct {
    s32 pos;
    s32 size;
    u8 *buf;
} BitStream;

typedef struct {
    u16 cnt;
    u8 b2;
    P2 b3;
    u8 b5;
    s8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
    T32 t;
} St;

typedef struct {
    u32 a;
    u8 b0, b1, b2, b3;
    u32 c0, c1, c2, c3, c4, c5;
    u8 d0, d1, d2, d3;
} A24;

typedef struct {
    u32 w[3];
} W3;

typedef struct {
    u8 a, b, c, d;
    u16 e;
    s8 f;
    u8 g, h, i, j, k;
    void *l;
    void *m;
    W3 n;
} B20;

typedef struct {
    St cur;
    St saved;
    A24 a24;
    B20 b20;
    u8 *pa0;
    u8 **tbl;
    Cmd *base1;
    Cmd *base2;
    Cmd *cur1;
    Cmd *cur2;
    s32 n1;
    s32 n2;
    u8 id;
} Snd;

typedef struct {
    A24 a24;
    B20 b20;
} Pair;

typedef struct {
    Pair ch[2];
    u8 *data[2];
} Ins;

typedef struct {
    u8 p0[0x24];
    A24 a24;
} X0;

typedef struct {
    u8 p0[0xa0];
    B20 b20;
} X4;

typedef struct {
    u8 v;
    u8 pad[0x23];
} E;

typedef struct {
    X0 *p0;
    X4 *p4;
    u8 p8[0xc];
    u8 *p14;
    u8 p18[0xa];
    u16 f22;
    u8 p24[2];
    u8 b26;
    u8 p27[0x1b];
    E e[32];
} G;

typedef struct {
    u16 a, b;
} Seq;

extern "C" {
extern Snd *data_0213e6f8;
extern s32 data_0213d868;
extern u8 data_0213d7b0[];
extern Seq data_0212558c[];
extern u8 data_021424f8[];
extern G *data_021424e0[];
extern G *data_021424d4;

void func_020a7850(s32, s32, s32);
void func_0203d6ac(BitStream *);
void func_020d508c(void);
void *func_0204688c(s32, s32, s32);
void func_02046384(void *, s32, s32);
s32 func_0204e1fc(s32, s32, s32);
void func_0203d5f8(BitStream *, s32, s32);
void *func_02046880(s32, s32, s32);
void func_0204e688(s32, s32, s32, s32, void *, s32);
void func_020462cc(void *, void *, u32);
void func_020d7028(void *, void *, s32, s32);
s32 func_0203d3e0(BitStream *, s32);
void func_020ac318(BitStream *, Cmd *, s32 *, u8 *, Snd *);
void func_020abad4(BitStream *, Cmd *, s32 *);
void func_0203d5c4(BitStream *);
void func_020d544c(s32);
void func_020d62f0(void);
void func_020d8828(s32);
void func_020d5f80(S12 *);
void func_020d5cb8(S12);
void func_020d5f2c(S12 *, s32, s32, s32, s32);
void func_020a8898(Ins *, s32);
void func_020d41e4(s32, u32);
void func_020a93d8(void *, s32);
void func_020a9278(Snd *);
void func_020d4d08(void (*)(s32, s32, s32));
void func_020d62a0(void);
void func_0203d674(BitStream *);
void func_020a8068(s32 arg0, u8 *arg1);
}

inline void *operator new[](size_t size, s32 a, s32 b) {
    return func_02046880(size, a, b);
}

void func_020a8068(s32 arg0, u8 *arg1) {
    u8 id;
    BitStream f;
    S12 r2;
    S12 r;
    Ins ins;
    Snd *s;
    G *g;
    s32 i;
    s32 type;
    s32 val;

    func_0203d6ac(&f);
    func_020d508c();
    s             = (Snd *) func_0204688c(0xc4, 3, 4);
    data_0213e6f8 = s;
    func_02046384(s, 0, 0xc4);
    s->id = 0;
    func_0203d5f8(&f, func_0204e1fc(data_0213d868, 2, 1) * 8, 3);
    s->pa0 = new(3, 4) u8[func_0204e1fc(data_0213d868, 3, 1) * 2];
    if (arg1 == 0) {
        func_0204e688(data_0213d868, 2, *(s32 *) (data_0213d7b0 + 0xa4), arg0, f.buf, 0);
        func_0204e688(data_0213d868, 3, *(s32 *) (data_0213d7b0 + 0xa4), arg0, s->pa0 + 0x3fe0, 0);
    } else {
        func_020462cc(f.buf, arg1, 0x3e0);
        func_020462cc(s->pa0 + 0x3fe0, arg1 + 0x3e0, 0x3fe0);
    }
    func_020d7028(s->pa0, s->pa0 + 0x3fe0, 0x7fc0, 0);
    f.pos    = 0x80;
    s->n1    = func_0203d3e0(&f, 0x10);
    f.pos    = f.pos - 0x10;
    s->base1 = new(3, 4) Cmd[s->n1];
    func_020ac318(&f, s->base1, &s->n1, &id, s);
    s->cur1  = s->base1;
    s->n2    = func_0203d3e0(&f, 0x10);
    f.pos    = f.pos - 0x10;
    s->base2 = new(3, 4) Cmd[s->n2];
    func_020abad4(&f, s->base2, &s->n2);
    s->cur2 = s->base2;
    func_0203d5c4(&f);
    func_020d544c(data_0212558c[id].a);
    func_020d62f0();
    func_020d8828(0x20);
    data_021424f8[9] = 0x20;
    if (s->cur.ba < 13) {
        val  = s->cur.ba * s->cur.ba * 0x2c + 0x200;
        type = 3;
        goto play;
    }
    if (s->cur.ba > 13) {
        val  = (s->cur.ba - 12) * 100;
        type = 4;
        goto play;
    }
    func_020d5f80(&r2);
    func_020d5cb8(r2);
    goto after;
play:
    func_020d5f2c(&r, type, 0x8000, val, s->cur.bb + 1);
    func_020d5cb8(r);
after:
    g             = data_021424e0[s->id];
    data_021424d4 = g;
    g->b26        = 0x40;
    for (i = 0; i < 32; i++) {
        ((u8 *) &s->cur.t)[i] = g->e[i].v;
    }
    s->a24 = g->p0->a24;
    s->b20 = g->p4->b20;
    /* one channel only: Ins has room for two */
    for (i = 0; i < 1; i++) {
        ins.data[i] = s->pa0;
        func_020a8898(&ins, i);
    }
    for (i = 0; i < 1; i++) {
        g->p0->a24 = ins.ch[i].a24;
    }
    g->p4->b20 = ins.ch[0].b20;
    func_020d41e4(s->id, s->cur.bc);
    s->saved = s->cur;
    func_020a93d8(&s->tbl, 0);
    g->p14     = s->tbl[s->cur.bd << 1];
    s->cur.cnt = *g->p14 + 1;
    g->p14++;
    g->f22 = 0x100;
    func_020a9278(s);
    func_020d4d08(func_020a7850);
    func_020d62a0();
    func_0203d674(&f);
}
