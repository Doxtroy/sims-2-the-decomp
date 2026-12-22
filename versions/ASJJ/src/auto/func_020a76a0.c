/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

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
    u8 b[4];
    u32 c[6];
    u8 d[4];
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
    void *pa0;
    void **tbl;
    Cmd *base1;
    Cmd *base2;
    Cmd *cur1;
    Cmd *cur2;
    s32 n1;
    s32 n2;
} Snd;

typedef struct {
    u8 p0[0x24];
    A24 a24;
} X0;

typedef struct {
    u8 p0[0xa0];
    B20 b20;
} X4;

typedef struct {
    u8 f0;
    u8 f1;
    u8 p2[0x20];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    X0 *p0;
    X4 *p4;
    u8 p8[0xc];
    u8 *p14;
    u8 p18[0xa];
    u16 f22;
    u8 p24[4];
    u8 b28;
    u8 p29[0x12];
    u8 b3b;
    C ch[3];
} G;

extern G *data_02141ff4;
extern Snd *data_0213e220[3];
extern volatile u8 data_02142018[];

void func_020d056c(void);
void func_020d3748(s32, s32, s32, s32);
void func_020a90c8(Snd *);
void func_020d5a6c(S12 *);
void func_020d57a4(S12);
void func_020d5a18(S12 *, s32, s32, s32, s32);
void func_020d3cd0(s32, u32);
void func_020a97ec(Cmd *, Snd *, void **, s32);
void func_020d220c(u8, s32);
void func_020a95d8(Cmd *, Snd *);
void func_02046830(void *);
void func_02046858(void *);
void func_020d8208(S12);
void func_020d47f4(s32);
void func_020d8314(s32);
void func_020d4868(s32, s32, s32);

void func_020a76a0(s32 a, s32 b, s32 c) {
    S12 v;
    S12 v2;
    S12 r2;
    S12 r;
    G *g;
    u32 idx;
    Cmd *end1;
    Cmd *end2;
    s32 done;
    s32 i;
    Snd *s;

    g   = data_02141ff4;
    idx = g->b3b;
    s   = data_0213e220[idx];
    if (s == 0) {
        goto end;
    }
    if (a == 4) {
        end1 = s->base1 + s->n1;
        end2 = s->base2 + s->n2;
        done = 0;
        if (c != 0) {
            g->f22++;
            s->cur.cnt--;
            if (s->cur.cnt == 0) {
                if ((s->cur1 == 0 || s->cur1 >= end1) && (s->cur2 == 0 || s->cur2 >= end2)) {
                    u32 type;
                    s32 val;
                    if (data_02141ff4->b3b == 2) {
                        func_020d056c();
                        data_02141ff4->b28 = 0;
                        func_020d3748(0, 0xff, 0x80, 4);
                        return;
                    }
                    s->cur1    = s->base1;
                    s->cur2    = s->base2;
                    s->cur.cnt = s->saved.cnt;
                    s->cur.b2  = s->saved.b2;
                    s->cur.b3  = s->saved.b3;
                    s->cur.b5  = s->saved.b5;
                    s->cur.b6  = s->saved.b6;
                    s->cur.b7  = s->saved.b7;
                    s->cur.b8  = s->saved.b8;
                    s->cur.b9  = s->saved.b9;
                    s->cur.ba  = s->saved.ba;
                    s->cur.bb  = s->saved.bb;
                    s->cur.bc  = s->saved.bc;
                    s->cur.bd  = s->saved.bd;
                    s->cur.t   = s->saved.t;
                    func_020a90c8(s);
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
                    func_020d5a6c(&r2);
                    func_020d57a4(r2);
                    goto after;
                play:
                    func_020d5a18(&r, type, 0x8000, val, s->cur.bb + 1);
                    func_020d57a4(r);
                after:
                    func_020d3cd0(data_02141ff4->b3b, s->cur.bc);
                    done = 1;
                }
                g = data_02141ff4;
                if (g->b3b == 2) {
                    *(void **) &g->p14 = s->tbl[4];
                } else {
                    *(void **) &g->p14 = s->tbl[s->cur.bd << 1];
                }
                s->cur.cnt = *data_02141ff4->p14 + 1;
                data_02141ff4->p14++;
            }
            if (s->cur1 != 0 && s->cur1 < end1 && !done) {
                func_020a97ec(s->cur1, s, s->tbl, 1);
                while ((s->cur1++)->op != 10) {
                }
                if (s->cur2 >= end2) {
                    for (i = 0; i < 3; i++) {
                        C *ch   = &data_02141ff4->ch[i];
                        ch->f0  = 0x7f;
                        ch->f1  = 0;
                        ch->f22 = 1;
                        func_020d220c(i, 0);
                    }
                }
            }
        }
        if (s->cur2 != 0 && s->cur2 < end2 && !done) {
            func_020a95d8(s->cur2, s);
            while ((s->cur2++)->op != 10) {
            }
        }
    } else if (a == 6) {
        s32 other = 0;
        s32 i;
        for (i = 0; i < 3; i++) {
            if (i != idx && data_0213e220[i] != 0) {
                other = 1;
            }
        }
        if (idx == 2) {
            void **tbl;
            s32 j;
            func_02046830(s->base2);
            tbl = s->tbl;
            for (j = 0; j < 5; j++) {
                if (tbl[j] != 0) {
                    func_02046858(tbl[j]);
                }
            }
            func_02046830(tbl);
            func_02046858(data_0213e220[data_02141ff4->b3b]);
            data_0213e220[data_02141ff4->b3b] = 0;
            if (!other) {
                func_020d5a6c(&v);
                func_020d8208(v);
                func_020d47f4((s32) func_020d4868);
            }
        } else {
            void **tbl;
            s32 j;
            A24 *d;
            B20 *e;
            func_02046830(s->pa0);
            func_02046830(data_02141ff4->p4->b20.l);
            func_02046830(data_02141ff4->p4->b20.m);
            d       = &data_02141ff4->p0->a24;
            d->a    = s->a24.a;
            d->b[0] = s->a24.b[0];
            d->b[1] = s->a24.b[1];
            d->b[2] = s->a24.b[2];
            d->b[3] = s->a24.b[3];
            d->c[0] = s->a24.c[0];
            d->c[1] = s->a24.c[1];
            d->c[2] = s->a24.c[2];
            d->c[3] = s->a24.c[3];
            d->c[4] = s->a24.c[4];
            d->c[5] = s->a24.c[5];
            d->d[0] = s->a24.d[0];
            d->d[1] = s->a24.d[1];
            d->d[2] = s->a24.d[2];
            d->d[3] = s->a24.d[3];
            e       = &data_02141ff4->p4->b20;
            e->a    = s->b20.a;
            e->b    = s->b20.b;
            e->c    = s->b20.c;
            e->d    = s->b20.d;
            e->e    = s->b20.e;
            e->f    = s->b20.f;
            e->g    = s->b20.g;
            e->h    = s->b20.h;
            e->i    = s->b20.i;
            e->j    = s->b20.j;
            e->k    = s->b20.k;
            e->l    = s->b20.l;
            e->m    = s->b20.m;
            e->n    = s->b20.n;
            func_02046830(s->base1);
            func_02046830(s->base2);
            tbl = s->tbl;
            for (j = 0; j < 5; j++) {
                if (tbl[j] != 0) {
                    func_02046858(tbl[j]);
                }
            }
            func_02046830(tbl);
            func_02046858(data_0213e220[data_02141ff4->b3b]);
            data_0213e220[data_02141ff4->b3b] = 0;
            if (!other) {
                func_020d8314(0x10);
                data_02142018[9] = 0x10;
                func_020d5a6c(&v2);
                func_020d8208(v2);
                func_020d47f4((s32) func_020d4868);
            }
        }
    }
end:
    func_020d4868(a, b, c);
}
