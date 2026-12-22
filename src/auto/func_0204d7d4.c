/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Col4 {
    u8 a, b, c, d;
} Col4;

typedef struct Rec {
    Col4 col;
    s32 e;
    s32 f;
    u8 g, h;
    u16 i;
    u16 j;
    u8 k, l;
} Rec;

typedef struct Ent {
    Rec r;
    s32 idx;
    s32 n;
    u8 x1c;
    u8 active;
    u8 result;
    u8 computed;
} Ent;

typedef struct CopyJob {
    void *buf;
    s32 type;
    s32 slot;
    s32 g;
    s32 seq;
    s32 srcPage;
    s32 dstPage;
    s32 remaining;
    void (*done)(s32);
    s32 pos;
    u8 readNext;
} CopyJob;

typedef struct T1 {
    Ent **grid;
    s32 count;
    s32 size;
    s32 base;
    s32 freePage;
    s32 seq;
} T1;

typedef struct T2 {
    s32 x0;
    s32 x4;
    s32 w;
    s32 stride;
    s32 x10;
    s32 x14;
} T2;

typedef struct Mgr {
    s32 x0;
    u8 ok;
    u8 x5;
} Mgr;

extern CopyJob data_0213d890;
extern T1 data_0213d8bc[];
extern T2 data_0211e71c[];
extern Ent *data_0213d86c[];
extern Mgr *data_0213d868;

u8 func_0203b3e0(void);
void func_0203b594(s32, s32, void *, void (*)(s32), s32);
void func_0204681c(void *);
void func_0204d550(s32);
void func_0204db94(Mgr *, s32);
void func_0210a69c(void *, void *);

static inline u16 CalcSum(u16 *q, s32 n) {
    u16 sum = 0;
    n >>= 1;
    while (n--) {
        sum += *q++;
    }
    return -sum;
}

/* Page copy driver, called again each time a page is done: checks the last write, then takes the next page of the
   slot. A valid source page is copied by func_0204d550; otherwise only a fresh record header is written. */
void func_0204d7d4(s32 arg0) {
    T2 *d = &data_0211e71c[data_0213d890.type];
    Ent *e;
    Ent *src;
    s32 addr;
    s32 w;

    if (data_0213d890.remaining < d->w) {
        data_0213d868->ok = func_0203b3e0();
        if (data_0213d868->ok == 0) {
            func_0204681c(data_0213d890.buf);
            data_0213d86c[data_0213d890.type][data_0213d890.dstPage].active = 0;
            if (data_0213d890.done) {
                data_0213d890.done(arg0);
            }
            return;
        }
        func_0204db94(data_0213d868, data_0213d890.type);
    }
    if (data_0213d890.remaining-- == 0) {
        func_0204681c(data_0213d890.buf);
        if (data_0213d890.done) {
            data_0213d890.done(arg0);
        }
        return;
    }
    data_0213d890.dstPage = data_0213d8bc[data_0213d890.type].freePage;
    if (data_0213d890.slot >= 0) {
        w   = data_0211e71c[data_0213d890.type].w;
        src = data_0213d8bc[data_0213d890.type].grid[w * data_0213d890.slot + data_0213d890.remaining];
        if (src != 0 && !(src->r.k & 1)) {
            data_0213d890.srcPage =
                data_0213d8bc[data_0213d890.type].grid[d->w * data_0213d890.slot + data_0213d890.remaining]->n;
            data_0213d890.pos      = 0;
            data_0213d890.readNext = 1;
            func_0204d550(0);
            return;
        }
    }
    e           = &data_0213d86c[data_0213d890.type][data_0213d890.dstPage];
    addr        = data_0213d890.dstPage * d->stride + data_0213d8bc[data_0213d890.type].base;
    e->computed = 1;
    e->result   = 1;
    e->active   = 1;
    e->r.f      = data_0213d890.seq++;
    e->r.g      = data_0213d890.g;
    e->r.h      = data_0213d890.remaining;
    e->r.e      = d->x4;
    func_0210a69c(e, d);
    e->r.k = 1;
    e->r.i = 0;
    e->r.i = CalcSum((u16 *) e, sizeof(Rec));
    func_0203b594(addr, sizeof(Rec), e, func_0204d7d4, 0);
}
