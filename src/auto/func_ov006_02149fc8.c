/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a;
    u8 b;
    u8 c;
    u16 d;
    u8 e;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} S8x;
typedef struct {
    s32 a;
    s32 b;
} SW;

extern s32 data_02139fa4;
extern u8 *volatile data_0213e434;
extern u8 *data_0213e580;

void func_02048108(s32, s32, s32, s32, s32, s32);
s32 func_020d59bc(s32);
u8 *func_0208afd0(s32);
s32 func_02082924(u8 *, s32, u8 *, u8 *);
s32 func_0207d2cc(u8 *, s32, s32);
void func_0208282c(u8 *, s32);
void func_02001944(s32);
s32 func_0204cbb4(s32, s32);
void func_02088610(u8 *, u8 *, s32, s32, s32);
void func_02018af8(u8 *, s32, s32, s32);
void func_020828ac(u8 *, s32, s32);
void func_02001914(void);
void func_02083d60(u8 *, s32);
void func_0208297c(u8 *, s32, s32, s32);
void func_02084874(u8 *, s32);

void func_ov006_02149fc8(u8 *arg0) {
    u8 fr[4];
    S8x m;
    // DECL-BEGIN
    u8 *o;
    s32 idx;
    u32 r4;
    u8 *r6;
    s32 t;
    s32 h;
    // DECL-END

    o       = *(u8 **) (arg0 + 0x2C);
    t       = o[0x8C];
    o[0x8C] = 0;
    if (t != 0) {
        func_02048108(data_02139fa4, 0xC, 1, 0, 0, 0);
        func_020d59bc(0x160);
        return;
    }
    o       = *(u8 **) (arg0 + 0x30);
    t       = o[0x8C];
    o[0x8C] = 0;
    if (t == 0) {
        return;
    }
    idx = *(s32 *) (arg0 + 0x4C);
    if ((*(u8 **) (arg0 + idx * 4 + 0x34))[0x94] == 1) {
        func_020d59bc(0x171);
        return;
    }
    r4                = *(u16 *) (data_0213e434 + idx * 2 + 0x28);
    r6                = func_0208afd0(r4);
    *(u16 *) (fr + 2) = 0x14B;
    fr[0]             = 0;
    h                 = *(u16 *) (*(u8 **) (arg0 + 0x24) + 0xA);
    o                 = data_0213e434;
    func_02082924(o + 0x2FA4, h, fr + 2, fr);
    if (*(s32 *) (arg0 + 0x4C) < 0) {
        goto fail;
    }
    if (*(s16 *) (r6 + 0xE) == -1) {
        if (*(u16 *) (fr + 2) != r4) {
            goto fail;
        }
    }
    arg0[0x50] = (func_0207d2cc(data_0213e434 + 0x21DC, *(u16 *) (*(u8 **) (arg0 + 0x24) + 0xA), r4) == 0);
    func_0208282c(data_0213e434 + 0x21DC + *(u16 *) (*(u8 **) (arg0 + 0x24) + 0xA) * 0x2C, 5);
    func_02001944(0);
    t = func_0204cbb4(0, 4);
    o = *(u8 **) (arg0 + 0x24);
    func_02088610(o + 0x214, o, 2, (u16) t, 0x3C);
    o = *(u8 **) (arg0 + 0x24);
    h = *(u16 *) (o + 0xA);
    if ((u16) (h + 0xFFCB) <= 1) {
        func_02018af8(o + 0x128, 0x5A, *(u16 *) (data_0213e434 + *(s32 *) (arg0 + 0x4C) * 2 + 0x28), 2);
    } else if (h == 5) {
        if (r4 >= 0x132 && r4 <= 0x148) {
            u8 *q = data_0213e434 + 0x21DC;
            func_020828ac(q + 0xDC, 5, 1);
            q = data_0213e434;
            q += 0x4000;
            *(s32 *) (q + 0x4D4) = *(s32 *) (q + 0x80C);
            arg0[0x50]           = 0;
            m.a                  = 0xBF;
            m.f0                 = 0;
            m.b                  = 0;
            m.c                  = 0;
            m.f1                 = 0;
            m.e                  = 0x3F;
            m.d                  = 0x58;
            m.f2                 = 0;
            func_02048108(data_02139fa4, 0xE, 1, *(s32 *) (data_0213e580 + 0xF8), ((SW *) &m)->a, ((SW *) &m)->b);
        }
    }
    func_02001914();
    func_02083d60(data_0213e434 + 0x18, *(s32 *) (arg0 + 0x4C));
    if (arg0[0x50] != 0) {
        func_02048108(data_02139fa4, 0xC, 1, 0, 0, 0);
    }
    func_020d59bc(0x159);
    if (*(u16 *) (fr + 2) != r4) {
        return;
    }
    func_0208297c(data_0213e434 + 0x2FA4, *(u16 *) (*(u8 **) (arg0 + 0x24) + 0xA), 0x14B, 0);
    func_02001944(0);
    if (fr[0] != 0) {
        func_02084874(*(u8 **) (data_0213e580 + 0xFC), fr[0]);
    }
    func_02001914();
    return;
fail:
    func_020d59bc(0x171);
}
