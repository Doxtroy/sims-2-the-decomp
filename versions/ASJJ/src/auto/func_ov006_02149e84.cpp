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
    u8 raw[0x10];
    s32 f10;
    u8 raw2[0x8];
    s16 f1c;
    u8 raw3[0xe];
    s32 f2c;
    s16 f30;
    u8 raw4[0x16];
} Blk;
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

extern "C" {
extern H data_ov006_0214a5c0;
extern H data_ov006_0214a5bc;
extern H data_ov006_0214a5c4;
extern s32 data_027e0000;
extern u8 *data_0213df5c;
extern u8 data_ov006_0214a5c8[];
extern u8 data_0212faf8[];
extern u8 data_ov006_0214a5d0[];
extern u8 data_ov006_0214a5e0[];
extern u8 data_ov006_0214a6c0[];
extern Pos data_ov006_0214a720[];
extern u8 *data_0213e0a8;

void func_0203cfe4(s32);
void func_0203cef8(s32);
void func_0203d23c(s32, H);
void func_0203e270(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void func_0203cc3c(s32, s32);
void func_02051dbc(H);
void func_02051b54(s32, s32, s32);
u8 *func_0208aed4(s32);
void func_0203de54(s32, s32, s32, s32);
s32 func_020826c8(u8 *);
void func_02051a84(s32, u8 *);
void func_02050a80(u8 *);
u8 *func_020524a8(s32);
void func_0205134c(s32, s32, s32, u8 *, s32);
void func_02050718(s32, s32, s32, s32, s32);
u8 *func_020468a0(s32, s32, s32);
u8 *func_020170bc(u8 *, s32);
void func_02016700(u8 *, void *);
void func_02017760(u8 *, u16);
void func_020172b4(u8 *, W);
void func_02017378(u8 *, W, W, W, s32);
void *func_0208aebc(s32);
void func_ov006_021496ac(u8 *, s32);
void func_02001944(s32);
void func_020269fc(Blk *);
s16 func_0200aac4(u8 *, s32);
void func_020117e8(u8 *, s32, Blk *, s32);
void func_0200fb30(s32, s32, s32);
void func_02011080(s32, u8 *, s32);
void func_02001914(void);
void func_02018ac4(Blk *);

void func_ov006_02149e84(u8 *arg0) {
    struct {
        H h;
        u16 pad;
        W w1;
        s32 v1a[2];
        W w2;
        s32 v1b[2];
        W a, b, c, d;
        HH hh2;
        s32 v2[4];
        s32 t[2];
        HH hh1;
        B4 bb1;
        B4 bb2;
        u8 buf[0x40];
        Blk blk;
    } fr;
    u8 *pp;
    u8 *r4;
    u8 *o;
    u8 *p;
    s32 x, y;
    s32 i;
    void *r6;
    s32 *dp;
    s32 w;

    *(u8 **) (arg0 + 0x24) = *(u8 **) (arg0 + 8);
    func_0203cfe4(0);
    func_0203cef8(0x1000);
    func_0203d23c(3, data_ov006_0214a5c0);
    pp                = (u8 *) &fr.bb1;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh1;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e270(3, 0xe2d, 1, 0x10, 0, 0x10, fr.hh1, fr.bb1, 0x100);
    fr.h = data_ov006_0214a5bc;
    func_0203d23c(0, fr.h);
    func_0203cc3c(0, 0);
    func_02051dbc(fr.h);
    func_02051b54(3, 0, 0);
    r4 = func_0208aed4(*(u16 *) (*(u8 **) (arg0 + 0x24) + 0xa));
    func_0203d23c(1, data_ov006_0214a5c4);
    func_0203cc3c(1, 0);
    pp       = (u8 *) &fr.bb2;
    pp[0]    = 0;
    pp[1]    = 0;
    pp[2]    = 0;
    pp[3]    = 0;
    fr.hh2.a = 0x14;
    fr.hh2.b = 5;
    func_0203e270(1, *(u16 *) (r4 + 0xa), 1, 0, 0, 0, fr.hh2, fr.bb2, 1);
    func_0203de54((s32) ((u16 *) ((data_027e0000 << 10) + 0x05000000) + 0x50), *(u16 *) (r4 + 0xc), 0x50, 0xb0);
    func_02051a84(func_020826c8(data_0213df5c + 0x21e4 + *(u16 *) (*(u8 **) (arg0 + 0x24) + 0xa) * 0x2c), fr.buf);
    func_02050a80(fr.buf);
    func_0205134c(1, 0x80, 0xc, func_020524a8(0x976), 1);
    func_02050718(0x20, 1, 0x2e, 0x2e, 0);

    o = func_020468a0(0x74, 0, 4);
    if (o != NULL) {
        o = func_020170bc(o, 0);
    }
    *(u8 **) (arg0 + 0x28) = o;
    p                      = *(u8 **) (arg0 + 0x28);
    *(s32 *) (p + 0x14)    = (*(s32 *) (p + 0x14) & ~0xf000) | 0x2000;
    p                      = *(u8 **) (arg0 + 0x28);
    *(s32 *) (p + 0x14)    = *(s32 *) (p + 0x14) & ~0xc00;
    func_02016700(*(u8 **) (arg0 + 0x28), data_ov006_0214a5c8);
    p                = *(u8 **) (arg0 + 0x28);
    *(s32 *) (p + 4) = *(s32 *) (p + 4) & ~1;

    o = func_020468a0(0xa0, 0, 4);
    if (o != NULL) {
        func_02017760(o, 0);
        *(u8 **) o          = data_0212faf8;
        *(u8 **) (o + 0x90) = data_ov006_0214a5d0;
        *(s32 *) (o + 0x94) = 0;
        *(s32 *) (o + 0x98) = 0;
        o[0x9c]             = 1;
        o[0x9d]             = 0;
        ((VA *) o)->f9(o[0x9d]);
    }
    *(u8 **) (arg0 + 0x2c) = o;
    p                      = *(u8 **) (arg0 + 0x2c);
    *(s32 *) (p + 4)       = *(s32 *) (p + 4) | 1;
    fr.w1.v                = 0x10000;
    func_020172b4(*(u8 **) (arg0 + 0x2c), fr.w1);
    x                                        = 0xea000;
    fr.v1a[0]                                = x;
    fr.v2[0]                                 = x;
    *(s32 *) (*(u8 **) (arg0 + 0x2c) + 0x50) = x;
    y                                        = 0x13000;
    fr.v1a[1]                                = y;
    fr.v2[1]                                 = y;
    *(s32 *) (*(u8 **) (arg0 + 0x2c) + 0x54) = y;

    o = func_020468a0(0xa0, 0, 4);
    if (o != NULL) {
        func_02017760(o, 0);
        *(u8 **) o          = data_0212faf8;
        *(u8 **) (o + 0x90) = data_ov006_0214a5e0;
        *(s32 *) (o + 0x94) = 0;
        *(s32 *) (o + 0x98) = 0;
        o[0x9c]             = 1;
        o[0x9d]             = 0;
        ((VA *) o)->f9(o[0x9d]);
    }
    *(u8 **) (arg0 + 0x30) = o;
    p                      = *(u8 **) (arg0 + 0x30);
    *(s32 *) (p + 4)       = *(s32 *) (p + 4) | 1;
    fr.w2.v                = 0x10000;
    func_020172b4(*(u8 **) (arg0 + 0x30), fr.w2);
    x                                        = 0x7e000;
    fr.v1b[0]                                = x;
    fr.v2[2]                                 = x;
    *(s32 *) (*(u8 **) (arg0 + 0x30) + 0x50) = x;
    y                                        = 0x57000;
    fr.v1b[1]                                = y;
    fr.v2[3]                                 = y;
    *(s32 *) (*(u8 **) (arg0 + 0x30) + 0x54) = y;

    for (i = 0; i < *(s32 *) (data_0213df5c + 0x2164); i++) {
        r6 = func_0208aebc(((u16 *) (data_0213df5c + 0x28))[i]);
        o  = func_020468a0(0x98, 0, 4);
        if (o != NULL) {
            func_02017760(o, i);
            *(u8 **) o          = data_ov006_0214a6c0;
            *(u8 **) (o + 0x90) = arg0;
            o[0x94]             = 0;
        }
        ((u8 **) (arg0 + 0x34))[i] = o;
        p                          = ((u8 **) (arg0 + 0x34))[i];
        *(s32 *) (p + 0x14)        = (*(s32 *) (p + 0x14) & ~0xf000) | (((i + 3) & 0xf) << 12);
        p                          = ((u8 **) (arg0 + 0x34))[i];
        *(s32 *) (p + 0x14)        = (*(s32 *) (p + 0x14) & ~0xc00) | 0x400;
        func_02016700(((u8 **) (arg0 + 0x34))[i], r6);
        p                = ((u8 **) (arg0 + 0x34))[i];
        *(s32 *) (p + 4) = *(s32 *) (p + 4) | 1;
        fr.d.v           = 0x20000;
        fr.c.v           = 0x20000;
        fr.b.v           = -0x10000;
        fr.a.v           = -0x10000;
        func_02017378(((u8 **) (arg0 + 0x34))[i], fr.a, fr.b, fr.c, 0x20000);
        o       = ((u8 **) (arg0 + 0x34))[i];
        dp      = (s32 *) (o + 0x50);
        x       = data_ov006_0214a720[i].x;
        fr.t[0] = x;
        dp[0]   = x;
        y       = data_ov006_0214a720[i].y;
        fr.t[1] = y;
        dp[1]   = y;
    }
    if (*(s32 *) (data_0213df5c + 0x2164) == 0) {
        func_ov006_021496ac(arg0, -1);
    } else {
        func_ov006_021496ac(arg0, 0);
    }
    func_02001944(0);
    w = *(s32 *) (data_0213e0a8 + 0xf8);
    func_020269fc(&fr.blk);
    fr.blk.f10 = w;
    fr.blk.f1c = 0;
    fr.blk.f2c = 0;
    fr.blk.f30 = func_0200aac4(*(u8 **) (arg0 + 0x24), 1);
    func_020117e8(*(u8 **) (arg0 + 0x24), 8, &fr.blk, 0);
    func_0200fb30(w, 1, 0);
    func_02011080(w, *(u8 **) (arg0 + 0x24), 0);
    func_02001914();
    arg0[0x50] = 1;
    func_02018ac4(&fr.blk);
}
}
