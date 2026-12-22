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
typedef struct {
    u8 b[0x30];
} Entry;
typedef struct {
    Entry *cur;
    s32 x4;
    Entry e[3];
    u8 used[4];
    s32 curIdx;
    s32 xa0;
    s32 sel;
} Save;
extern Save data_0213d670;
extern H data_ov008_0214ae7c;
extern H data_ov008_0214ae78;
extern u8 data_0212feb8[];
extern u8 data_ov008_0214ae80[];
extern u8 data_ov008_0214ae90[];
extern Pos data_ov008_0214b0e8[];
extern u8 *data_02139e64;
extern u8 data_ov008_0214b0c8;

void func_0203cf38(s32);
void func_0203ce4c(s32);
void func_0203d190(s32, H);
void func_0203e1c4(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void func_0203cb90(s32, s32);
void func_02051b08(H);
void func_020519d8(s32, s32, s32);
void func_02050704(s32, s32, s32, s32, s32);
u8 *func_020521e0(s32);
s32 func_020512c0(s32, s32, s32, u8 *, s32);
u8 *func_02046814(s32, s32, s32);
void func_02017768(u8 *, u16);
void func_02017380(u8 *, W, W, W, W);
void func_ov008_0214a4f4(u8 *, s32);
void func_02058ac4(u8 *);

void func_ov008_0214aa2c(u8 *arg0) {
    struct {
        H h;
        u16 pad;
        W a, b, c, d;
        s32 v2[2];
        W a2, b2, c2, d2;
        s32 t[2];
        s32 t2y;
        HH hh;
        B4 bb;
    } fr;
    s32 i;
    u8 *pp;
    u8 *o;
    u8 *p;
    s32 *dp;
    s32 x, y;
    u8 *g;

    func_0203cf38(0);
    func_0203ce4c(0x1000);
    func_0203d190(3, data_ov008_0214ae7c);
    pp                = (u8 *) &fr.bb;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e1c4(3, 0x11E4, 0, 1, 1, 0x100, fr.hh, fr.bb, 0);
    fr.h = data_ov008_0214ae78;
    func_0203d190(1, fr.h);
    func_02051b08(fr.h);
    func_0203cb90(1, 0);
    func_02050704(0x20, 0x21, 6, 0x2E, 0);
    func_020519d8(3, 0, -1);
    if (*(s32 *) (arg0 + 4) == 0x1A) {
        *(s32 *) (arg0 + 0x74) = func_020512c0(1, 0x80, 0x12, func_020521e0(0xC), 1);
    } else {
        *(s32 *) (arg0 + 0x74) = func_020512c0(1, 0x80, 0x12, func_020521e0(0xA), 1);
    }
    fr.d.v = 0x10000;
    fr.c.v = 0x10000;
    fr.b.v = -0x10000;
    fr.a.v = -0x10000;
    for (i = 0; i < 3; i++) {
        o = func_02046814(0xA0, 0, 4);
        if (o != NULL) {
            func_02017768(o, i);
            *(u8 **) o          = data_0212feb8;
            *(u8 **) (o + 0x90) = data_ov008_0214ae80;
            *(s32 *) (o + 0x94) = 1;
            *(s32 *) (o + 0x98) = 0;
            o[0x9C]             = 1;
            o[0x9D]             = 0;
            ((VA *) o)->f9(o[0x9D]);
        }
        ((u8 **) (arg0 + 0x28))[i] = o;
        p                          = ((u8 **) (arg0 + 0x28))[i];
        *(s32 *) (p + 0x14)        = (*(s32 *) (p + 0x14) & ~0xC00) | 0x400;
        o                          = ((u8 **) (arg0 + 0x28))[i];
        dp                         = (s32 *) (o + 0x50);
        x                          = data_ov008_0214b0e8[i].x;
        fr.t[0]                    = x;
        dp[0]                      = x;
        y                          = data_ov008_0214b0e8[i].y;
        fr.t[1]                    = y;
        dp[1]                      = y;
        func_02017380(((u8 **) (arg0 + 0x28))[i], fr.a, fr.b, fr.c, fr.d);
        p = ((u8 **) (arg0 + 0x28))[i];
        if (data_0213d670.used[i] != 0) {
            *(s32 *) (p + 4) |= 1;
        } else {
            *(s32 *) (p + 4) &= ~1;
        }
        func_ov008_0214a4f4(arg0, i);
    }
    o = func_02046814(0xA0, 0, 4);
    if (o != NULL) {
        func_02017768(o, 0);
        *(u8 **) o          = data_0212feb8;
        *(u8 **) (o + 0x90) = data_ov008_0214ae90;
        *(s32 *) (o + 0x94) = 1;
        *(s32 *) (o + 0x98) = 0;
        o[0x9C]             = 1;
        o[0x9D]             = 0;
        ((VA *) o)->f9(o[0x9D]);
    }
    *(u8 **) (arg0 + 0x34) = o;
    p                      = *(u8 **) (arg0 + 0x34);
    *(s32 *) (p + 0x14)    = (*(s32 *) (p + 0x14) & ~0xC00) | 0x400;
    fr.v2[0]               = 0xE7000;
    fr.v2[1]               = 0x16000;
    o                      = *(u8 **) (arg0 + 0x34);
    dp                     = (s32 *) (o + 0x50);
    x                      = fr.v2[0];
    dp[0]                  = x;
    y                      = fr.v2[1];
    fr.t2y                 = y;
    dp[1]                  = y;
    fr.d2.v                = 0x10000;
    fr.c2.v                = 0x10000;
    fr.b2.v                = -0x10000;
    fr.a2.v                = -0x10000;
    func_02017380(*(u8 **) (arg0 + 0x34), fr.a2, fr.b2, fr.c2, fr.d2);
    g                    = data_02139e64;
    *(s32 *) (g + 0xD90) = 0;
    *(s32 *) (g + 0xD94) = 2;
    *(s32 *) (g + 0xD98) = 0x1D;
    *(s32 *) (g + 0xDA0) = 0xF;
    *(s32 *) (g + 0xD9C) = 0;
    g[0xDA4]             = 1;
    g[0xDA5]             = 0;
    *(s32 *) (g + 8)     = 0;
    func_02058ac4(g);
    data_ov008_0214b0c8 = 0;
}
}
