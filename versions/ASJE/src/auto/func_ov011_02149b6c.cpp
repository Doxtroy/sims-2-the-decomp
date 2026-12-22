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
extern H data_ov011_02149eb8;
extern H data_ov011_02149ebc;
extern H data_ov011_02149ec0;
extern u8 *data_0213e2f4;
extern u8 data_0212feb8[];
extern u8 data_ov011_02149ec4[];

void func_0203cf38(s32);
void func_0203ce4c(s32);
void func_0203d190(s32, H);
void func_0203cb90(s32, s32);
void func_0203e1c4(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void func_02051b08(H);
void func_020519d8(s32, s32, s32);
void func_02050a78(u8 *, s32);
s32 func_020521e0(u32);
void func_020515f4(s32, s32, s32, s32, s32, s32);
u8 *func_02046814(s32, s32, s32);
void func_02017768(u8 *, s32);
void func_020172bc(u8 *, W);

void func_ov011_02149b6c(u8 *arg0) {
    u8 *r4;
    u8 *pp;
    u16 h;
    s32 x, y;
    struct {
        H h14;
        volatile s32 v18;
        volatile s32 v1c;
        W w20;
        volatile s32 v24;
        volatile s32 v28;
        HH hh1;
        B4 bb1;
        HH hh2;
        B4 bb2;
    } fr;

    func_0203cf38(0);
    func_0203ce4c(0x1000);
    func_0203d190(3, data_ov011_02149eb8);
    pp                = (u8 *) &fr.bb1;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh1;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e1c4(3, 0x1042, 1, 0, 0, 0, fr.hh1, fr.bb1, 0);
    func_0203d190(2, data_ov011_02149ebc);
    pp                = (u8 *) &fr.bb2;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh2;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e1c4(2, 0x1041, 1, 0, 0, 0, fr.hh2, fr.bb2, 0);
    fr.h14 = data_ov011_02149ec0;
    func_0203d190(0, fr.h14);
    func_0203cb90(0, 0);
    func_02051b08(fr.h14);
    func_020519d8(7, 0, -1);
    h = *(u16 *) (arg0 + 0x2c);
    if (h == 0x4a8 || h == 0x509 || h == 0x657) {
        func_02050a78(data_0213e2f4 + 0x53, 0);
    }
    func_020515f4(0x80, 0x80, 0xa, 0xe3, func_020521e0(*(u16 *) (arg0 + 0x2c)), 1);
    r4 = func_02046814(0xa0, 0, 4);
    if (r4 != NULL) {
        func_02017768(r4, 0);
        *(u8 **) r4          = data_0212feb8;
        *(u8 **) (r4 + 0x90) = data_ov011_02149ec4;
        *(s32 *) (r4 + 0x94) = 1;
        *(s32 *) (r4 + 0x98) = 0;
        r4[0x9c]             = 1;
        r4[0x9d]             = 0;
        ((VA *) r4)->f9(r4[0x9d]);
    }
    *(u8 **) (arg0 + 0x24)                   = r4;
    x                                        = 0xea000;
    fr.v18                                   = x;
    fr.v24                                   = x;
    *(s32 *) (*(u8 **) (arg0 + 0x24) + 0x50) = x;
    y                                        = 0xab000;
    fr.v1c                                   = y;
    fr.v28                                   = y;
    *(s32 *) (*(u8 **) (arg0 + 0x24) + 0x54) = y;
    fr.w20.v                                 = 0x1c000;
    func_020172bc(*(u8 **) (arg0 + 0x24), fr.w20);
}
}
