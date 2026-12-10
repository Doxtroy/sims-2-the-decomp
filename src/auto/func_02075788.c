/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 slot[0x54];
    s32 count;
} Ent;

typedef struct {
    u8 pad0[0x7bc];
    u8 f7bc[0x1a];
    u8 b7d6;
} Sub;

typedef struct {
    u8 pad0[0x21dc];
    Sub sub;
    u8 pad29b3[0x3030 - 0x29b3];
    u8 f3030[0x41f8 - 0x3030];
    Ent ents[6];
    u8 pad4408[0x480c - 0x4408];
    s32 now;
} G;

extern G *data_0213e434;
extern s32 data_0211d850[];
extern s8 data_0211d858[];

s32 func_02073f7c(s32 i);
s32 func_0207355c(void *p, s32 id);
s32 func_020735cc(void *p);
u32 func_0204ca70(u32 n);
u8 *func_0208afd0(s32 id);
s32 func_020827a4(void *p, s32 n);
void func_02073b48(void *p, s32 a, s32 b);
void func_0205e398(void *p, s32 a, s32 b, s32 c, void *d, void *e);

static inline void Zero4(s32 *p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
}

static inline void ZeroB(u8 *p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
}

void func_02075788(u8 *arg0) {
    s32 list[6];
    s32 a[4];
    u8 b[4];
    s32 n;
    s32 i;
    s32 idx;
    s32 r;
    s32 byte;
    s32 k;
    s32 tk;
    s32 w;
    volatile s32 *ent;
    Sub *s;
    s32 *pa;
    u8 *pb;

    n                   = 0;
    *(s32 *) (arg0 + 4) = data_0213e434->now;
    for (i = 0; i < 6; i++) {
        if (func_0207355c(data_0213e434->ents, func_02073f7c(i)) != 0 && data_0213e434->ents[i].count != 0 &&
            (i != 5 || func_020735cc(data_0213e434->ents) == 0)) {
            list[n++] = i;
        }
    }
    if (n == 0) {
        return;
    }
    idx  = list[func_0204ca70((u16) (n - 1))];
    r    = func_0204ca70((u16) (data_0213e434->ents[idx].count - 1));
    byte = data_0213e434->ents[idx].slot[r * 4];
    k    = 0;
    ent  = data_0211d850;
    while (*ent != 0x14B) {
        if (byte == *ent) {
            break;
        }
        ent += 3;
        k++;
    }
    tk = k * 12;
    if (*(s32 *) ((u8 *) data_0211d850 + tk) == 0x14B) {
        return;
    }
    if (*(s8 *) ((u8 *) data_0211d858 + tk) == -1) {
        return;
    }
    pa    = (s32 *) &a;
    pa[0] = 0;
    pa[1] = 0;
    pa[2] = 0;
    pa[3] = 0;
    a[1]  = *(u16 *) (func_0208afd0(byte) + 8);
    pb    = (u8 *) &b;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    s     = &data_0213e434->sub;
    w     = func_020827a4(s->f7bc, s->b7d6 + 4);
    func_02073b48(data_0213e434->ents, idx, r);
    func_0205e398(data_0213e434->f3030, 0x2d, 0x49e, w, a, b);
}
