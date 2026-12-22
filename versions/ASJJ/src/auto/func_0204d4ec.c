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
    s32 x8;
    s32 g;
    s32 seq;
    s32 srcPage;
    s32 dstPage;
    s32 x1c;
    s32 x20;
    s32 pos;
    u8 readNext;
} CopyJob;

typedef struct Layout0211e724 {
    s32 value;
    u8 unk4[0x14];
} Layout0211e724;

typedef struct Base0213d8c8 {
    s32 base;
    u8 unk4[0x14];
} Base0213d8c8;

extern CopyJob data_0213d370;
extern Base0213d8c8 data_0213d3a8[];
extern Layout0211e724 data_0211e214[];
extern Ent *data_0213d34c[];

void func_0203b5c8(s32, s32, void *, void (*)(s32), s32);
void func_0203b65c(s32, s32, void *, void (*)(s32), s32);
void func_0204d770(s32);

static inline u16 CalcSum(u16 *q, s32 n) {
    u16 sum = 0;
    n >>= 1;
    while (n--) {
        sum += *q++;
    }
    return -sum;
}

/* One 0x400-byte step of a page copy: alternates between reading a block of the source page and writing it to
   the destination page. The first block written gets a new record header (sequence number and checksum). */
void func_0204d4ec(s32 arg0) {
    s32 addr;
    Ent *e;
    Rec *buf;

    if (data_0213d370.readNext) {
        data_0213d370.readNext = !data_0213d370.readNext;
        func_0203b65c(data_0213d370.srcPage * data_0211e214[data_0213d370.type].value +
                          (data_0213d370.pos + data_0213d3a8[data_0213d370.type].base),
                      0x400, data_0213d370.buf, func_0204d4ec, 0);
        return;
    }
    data_0213d370.readNext = !data_0213d370.readNext;
    addr                   = data_0213d370.dstPage * data_0211e214[data_0213d370.type].value +
           (data_0213d370.pos + data_0213d3a8[data_0213d370.type].base);
    if (data_0213d370.pos == 0) {
        e           = &data_0213d34c[data_0213d370.type][data_0213d370.dstPage];
        buf         = (Rec *) data_0213d370.buf;
        e->r.col    = buf->col;
        e->r.e      = buf->e;
        e->r.f      = buf->f;
        e->r.g      = buf->g;
        e->r.h      = buf->h;
        e->r.i      = buf->i;
        e->r.j      = buf->j;
        e->r.k      = buf->k;
        e->r.l      = buf->l;
        e->r.f      = data_0213d370.seq++;
        e->r.g      = data_0213d370.g;
        e->r.i      = 0;
        e->r.i      = CalcSum((u16 *) e, sizeof(Rec));
        buf->col    = e->r.col;
        buf->e      = e->r.e;
        buf->f      = e->r.f;
        buf->g      = e->r.g;
        buf->h      = e->r.h;
        buf->i      = e->r.i;
        buf->j      = e->r.j;
        buf->k      = e->r.k;
        buf->l      = e->r.l;
        e->computed = 1;
        e->result   = 1;
        e->active   = 1;
    }
    data_0213d370.pos += 0x400;
    if (data_0213d370.pos >= data_0211e214[data_0213d370.type].value) {
        func_0203b5c8(addr, 0x400, data_0213d370.buf, func_0204d770, arg0);
        return;
    }
    func_0203b5c8(addr, 0x400, data_0213d370.buf, func_0204d4ec, arg0);
}
