/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} H;
typedef struct {
    u16 a, b;
} HH;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    s32 v;
} W;
typedef struct {
    s32 x, y;
} Pos;
typedef struct {
    u16 a, b, c, d;
} Tbl;
typedef struct {
    u8 b[8];
} Anim;
typedef struct {
    u16 pri : 2;
    u16 chr : 3;
    u16 b5 : 1;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

struct Item {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
};

typedef struct {
    u8 raw[0x10];
    s32 f10;
    s32 f14;
    u8 f18;
    u8 pad[3];
} Blk;

typedef struct {
    u8 pad0[8];
    s32 x8;
    s32 xc;
    s32 x10;
    u8 pad14[0x2a - 0x14];
    BgCnt bg[5];
    Item *items[5];
    u8 *spr[5];
    u8 *spr2[2];
    s32 cur;
    s32 x68;
    s32 x6c;
    s32 x70;
    u8 x74;
    u8 pad75[3];
    s32 scr;
    s32 chr;
    u8 x80[0x40];
    BgCnt bg2[2];
    s32 xc4;
    u8 padc8[0xe4 - 0xc8];
    u8 xe4;
    u8 pade5[0x108 - 0xe5];
    u8 x108;
    u8 x109;
    u8 pad10a[2];
    u8 *x10c;
    u8 *x110;
} Obj;

extern "C" {
extern u8 data_02132160[];
extern u8 data_021321c4[];
extern u8 data_0213232c[];
extern u8 data_02132480[];
extern u8 data_02132580[];
extern u8 data_02132668[];
extern u8 data_02132118[];
extern u8 data_021320c4[];
extern u8 data_02132070[];
extern Tbl data_0211f888[];
extern BgCnt data_0211f830;
extern BgCnt data_0211f834;
extern BgCnt data_0211f82c;
extern u16 data_0211f838[];
extern Anim data_0211f858[];
extern Anim data_0211f860;
extern Anim data_0211f868;
extern Anim data_0211f870;
extern u8 *data_02139fa4;
extern u8 *data_0213e434;
extern Pos data_0213e438;
extern Pos data_0213e440[];
extern u8 *data_0213e580;
extern s32 data_027e0000;

void func_0203cfb0(s32);
u8 *func_0204688c(s32, s32, s32);
void func_02045a3c(void *);
void func_02045604(void *, s32);
s32 func_02052288(void);
s32 func_02044538(u16);
void func_0203d208(s32, BgCnt);
void func_0203e23c(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void *func_0203b9a8(s32);
void *func_020462cc(void *, void *, u32);
void func_0203de20(void *, s32, s32, s32);
void func_02051b80(BgCnt);
void func_0203c9f4(s32, s32, s32);
void func_02058b3c(u8 *);
void func_02049c08(s32, u16 *);
void func_0205077c(s32, s32, s32, s32, s32);
void func_02051a50(s32, s32, s32);
void func_02017768(u8 *, u16);
void func_02016708(u8 *, void *);
void func_020165bc(u8 *, u8);
void func_02017380(u8 *, W, W, W, s32);
void func_0203f144(u16, s32, s32);
u8 *func_0204686c(s32);
u8 *func_020170c4(u8 *, s32);
void func_0203f1b8(s32, s32, s32);
void func_02001944(s32);
void func_020379ac(Blk *);
void func_020117e8(s32, s32, Blk *, s32);
void func_02001914(void);
void func_02018acc(Blk *);

void func_020682ec(Obj *o) {
    struct {
        BgCnt h18;
        BgCnt h1a;
        BgCnt h1c;
        u16 pad;
        W a1, b1, c1, d1;
        W a2, b2, c2, d2;
        W a3, b3, c3, d3;
        s32 t3[2];
        s32 t1[2];
        s32 y2;
        s32 y3;
        HH hh;
        B4 bb;
        Blk blk;
    } fr;
    u8 *it;
    u8 *pb;
    u16 *ph;
    u8 *src;
    s32 i;
    void *dst;
    Item *im;
    BgCnt *bg;
    s32 m;
    u8 *g;
    s32 s;
    s32 x, y;
    s32 j;
    s32 n;
    u16 *pw;
    u8 *e;
    s32 k;
    u8 *q;
    s32 *dp;

    func_0203cfb0(0);
    it = func_0204688c(0x320, 0, 4);
    if (it != NULL) {
        *(u8 **) it          = data_02132160;
        *(s32 *) (it + 4)    = 1;
        it[8]                = 0;
        *(Obj **) (it + 0xc) = o;
        *(u8 **) it          = data_021321c4;
        *(s32 *) (it + 0x3c) = 0;
        *(s32 *) (it + 0x40) = 0;
        func_02045a3c(it + 0x298);
        func_02045a3c(it + 0x2cc);
        func_02045604(it + 0x298, 10);
        func_02045604(it + 0x2cc, 10);
    }
    o->items[0] = (Item *) it;
    it          = func_0204688c(0xe4, 0, 4);
    if (it != NULL) {
        *(u8 **) it          = data_02132160;
        *(s32 *) (it + 4)    = 3;
        it[8]                = 1;
        *(Obj **) (it + 0xc) = o;
        *(u8 **) it          = data_0213232c;
    }
    o->items[1] = (Item *) it;
    it          = func_0204688c(0x638, 0, 4);
    if (it != NULL) {
        *(u8 **) it          = data_02132160;
        *(s32 *) (it + 4)    = 3;
        it[8]                = 1;
        *(Obj **) (it + 0xc) = o;
        *(u8 **) it          = data_02132480;
    }
    o->items[2] = (Item *) it;
    it          = func_0204688c(0xb4, 0, 4);
    if (it != NULL) {
        *(u8 **) it          = data_02132160;
        *(s32 *) (it + 4)    = 3;
        it[8]                = 1;
        *(Obj **) (it + 0xc) = o;
        *(u8 **) it          = data_02132580;
    }
    o->items[3] = (Item *) it;
    it          = func_0204688c(0x2c, 0, 4);
    if (it != NULL) {
        *(u8 **) it          = data_02132160;
        *(s32 *) (it + 4)    = 3;
        it[8]                = 1;
        *(Obj **) (it + 0xc) = o;
        *(u8 **) it          = data_02132668;
    }
    o->items[4] = (Item *) it;

    src    = (u8 *) func_02044538(data_0211f888[func_02052288()].b);
    o->scr = 0;
    o->chr = 2;
    func_0203d208(2, data_0211f830);
    pb    = (u8 *) &fr.bb;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &fr.hh;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e23c(2, data_0211f888[func_02052288()].a, 0, 0, 0, 0x100, fr.hh, fr.bb, 0);
    fr.h1a = data_0211f830;
    for (i = 0; i < 5; i++) {
        im      = o->items[i];
        dst     = func_0203b9a8(i);
        bg      = &o->bg[i];
        *bg     = fr.h1a;
        bg->scr = i;
        bg->pri = *(s32 *) ((u8 *) im + 4);
        func_020462cc(dst, src, 0x600);
        o->scr++;
        src += 0x600;
    }
    func_0203de20(o->x80, 0x8a9, 0x40, 0x20);
    o->chr += 2;
    fr.h18     = data_0211f834;
    fr.h18.chr = o->chr++;
    fr.h18.scr = o->scr++;
    func_0203d208(1, fr.h18);
    func_02051b80(fr.h18);
    func_0203c9f4(1, 0, 0);
    fr.h1c        = data_0211f82c;
    o->bg2[0]     = fr.h1c;
    o->bg2[0].chr = o->chr;
    o->bg2[0].scr = o->scr++;
    o->bg2[1]     = fr.h1c;
    o->bg2[1].chr = o->chr++;
    o->bg2[1].scr = o->scr++;
    o->xe4        = 0;
    for (i = 0; i < 5; i++) {
        o->items[i]->f2();
    }
    o->scr++;
    g                    = data_02139fa4;
    s                    = o->scr;
    *(s32 *) (g + 0xd90) = 0;
    *(s32 *) (g + 0xd94) = 0;
    *(s32 *) (g + 0xd98) = s - 1;
    *(s32 *) (g + 0xda0) = 0;
    *(s32 *) (g + 0xd9c) = (s + 1) * 0x40;
    g[0xda4]             = 1;
    g[0xda5]             = 1;
    *(s32 *) (g + 8)     = 0;
    func_02058b3c(g);
    pw = data_0211f838;
    for (j = 0; j < 6; j++) {
        func_02049c08(j + 1, pw);
        pw++;
    }
    func_0205077c(0x20, 0x21, 6, 5, 0);
    func_0205077c(0x20, 0x21, 6, 5, 1);
    func_02051a50(3, 0, 0);

    for (m = 0; m < 5; m++) {
        e = func_0204688c(0x94, 0, 4);
        if (e != NULL) {
            func_02017768(e, (u16) m);
            *(u8 **) e           = data_02132118;
            *(Obj **) (e + 0x90) = o;
            *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xf000) | 0x1000;
            *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xc00) | 0x400;
            *(u32 *) (e + 0x10) &= ~0xc00;
            *(u32 *) (e + 0x10) &= ~0x2000;
            func_02016708(e, data_0211f858);
            *(u32 *) (e + 4) |= 1;
            func_020165bc(e, (u16) m);
            fr.d1.v = 0x10000;
            fr.c1.v = 0x10000;
            fr.b1.v = -0x10000;
            fr.a1.v = -0x10000;
            func_02017380(e, fr.a1, fr.b1, fr.c1, 0x10000);
            x                   = data_0213e440[(u16) m].x;
            fr.t1[0]            = x;
            *(s32 *) (e + 0x50) = x;
            y                   = data_0213e440[(u16) m].y;
            fr.t1[1]            = y;
            *(s32 *) (e + 0x54) = y;
        }
        o->spr[m] = e;
    }

    e = func_0204688c(0x98, 0, 4);
    if (e != NULL) {
        func_02017768(e, 0);
        *(u8 **) e           = data_021320c4;
        *(Obj **) (e + 0x90) = o;
        *(s32 *) (e + 0x94)  = 0;
        *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xf000) | 0x3000;
        *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xc00) | 0x400;
        *(u32 *) (e + 0x10) &= ~0xc00;
        *(u32 *) (e + 0x10) &= ~0x2000;
        func_02016708(e, &data_0211f868);
        if (data_0213e434[0x3035] != 0) {
            *(u32 *) (e + 4) |= 1;
        } else {
            *(u32 *) (e + 4) &= ~1;
        }
        fr.d2.v = 0x10000;
        fr.c2.v = 0x10000;
        fr.b2.v = -0x10000;
        fr.a2.v = -0x10000;
        func_02017380(e, fr.a2, fr.b2, fr.c2, 0x10000);
        x                   = data_0213e438.x;
        *(s32 *) (e + 0x50) = x;
        y                   = data_0213e438.y;
        fr.y2               = y;
        *(s32 *) (e + 0x54) = y;
    }
    o->x10c = e;
    e       = func_0204688c(0x98, 0, 4);
    if (e != NULL) {
        func_02017768(e, 0);
        *(u8 **) e           = data_02132070;
        *(Obj **) (e + 0x90) = o;
        *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xf000) | 0x3000;
        *(u32 *) (e + 0x14)  = (*(u32 *) (e + 0x14) & ~0xc00) | 0x400;
        *(u32 *) (e + 0x10) &= ~0xc00;
        *(u32 *) (e + 0x10) &= ~0x2000;
        func_02016708(e, &data_0211f870);
        if (*(u32 *) data_0213e434 & 0x20) {
            *(u32 *) (e + 4) |= 1;
        } else {
            *(u32 *) (e + 4) &= ~1;
        }
        fr.d3.v = 0x10000;
        fr.c3.v = 0x10000;
        fr.b3.v = -0x10000;
        fr.a3.v = -0x10000;
        func_02017380(e, fr.a3, fr.b3, fr.c3, 0x10000);
        x                   = data_0213e438.x;
        *(s32 *) (e + 0x50) = x;
        y                   = data_0213e438.y;
        fr.y3               = y;
        *(s32 *) (e + 0x54) = y;
        e[0x94]             = 0;
    }
    o->x110 = e;
    *(u32 *) (o->x10c + 4) &= ~1;
    *(u32 *) (o->x110 + 4) &= ~1;
    o->x74 = (*(u32 *) data_0213e434 & 0x20) == 0;
    func_0203f144(data_0211f838[4], 0x40, 0x10);
    for (n = 0, k = 0; n < 2; n++, k += 2) {
        e = func_0204686c(0x74);
        if (e != NULL) {
            e = func_020170c4(e, (u16) n);
        }
        o->spr2[n]          = e;
        q                   = o->spr2[n];
        *(u32 *) (q + 0x14) = (*(u32 *) (q + 0x14) & ~0xf000) | 0x4000;
        q                   = o->spr2[n];
        *(u32 *) (q + 0x14) = *(u32 *) (q + 0x14) & ~0xc00;
        func_02016708(o->spr2[n], &data_0211f858[n + 4]);
        q                = o->spr2[n];
        *(u32 *) (q + 4) = *(u32 *) (q + 4) | 0x10;
        q                = o->spr2[n];
        dp               = (s32 *) (q + 0x50);
        x                = data_0213e440[k].x;
        fr.t3[0]         = x;
        dp[0]            = x;
        y                = data_0213e440[k].y;
        fr.t3[1]         = y;
        dp[1]            = y;
        q                = o->spr2[n];
        *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
    }
    o->x70 = -1;
    if (*(u32 *) data_0213e434 & 0x80) {
        o->x6c = 2;
    } else {
        o->x6c = 0;
    }
    o->xc4  = 0;
    o->x108 = 0;
    o->x109 = 0;
    func_0203f1b8((data_027e0000 << 10) + 0x5000038, 0, 1);
    o->x68 = 1;
    o->cur = 0;
    func_0203d208(2, o->bg[o->cur]);
    e                   = o->spr[o->cur];
    *(u32 *) (e + 0x14) = (*(u32 *) (e + 0x14) & ~0xf000) | 0x2000;
    func_02016708(e, &data_0211f860);
    func_020165bc(e, *(u16 *) (e + 0xa));
    o->items[o->cur]->f4();
    if (o->x8 == 1) {
        func_02001944(0);
        func_020379ac(&fr.blk);
        fr.blk.f10 = o->xc;
        fr.blk.f14 = o->x10;
        fr.blk.f18 = 0;
        func_020117e8(*(s32 *) (data_0213e580 + 0xf8), 0x33, &fr.blk, 0);
        func_02001914();
        func_02018acc(&fr.blk);
    }
}
}
