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
    u8 a, b;
    u16 c;
} Ent;
typedef struct {
    u8 a, b;
} P2;
typedef struct {
    s16 x, y, w, h;
} Rc;
typedef struct {
    u8 raw[8];
} Def;

typedef struct {
    u8 raw[0x24];
    u8 **objs;
    s32 off;
    u8 list[0x40];
    u32 count;
    u32 sel;
    u32 shown;
} Menu;

extern u8 data_0213d7b0[];
extern s32 data_0213d868;
extern u8 *data_0213e434;
extern u8 *data_0213e580;
extern H data_ov005_0214aab8;
extern H data_ov005_0214aabc;
extern H data_ov005_0214aac0;
extern P2 data_ov005_0214aac8[];
extern P2 data_ov005_0214aad4[];
extern Def data_ov005_0214aae4[];
extern Rc data_ov005_0214ab24[];
extern Ent data_ov005_0214abbc[];
extern u8 data_ov005_0214ac34[];
extern u8 data_ov005_0214ac80[];

void func_0203cfb0(s32);
void func_0203cec4(s32);
void func_0203d208(s32, H);
void func_0203e23c(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void func_0203cc08(s32, s32);
void func_02051b80(H);
void func_02051a50(s32, s32, s32);
u8 *func_02052258(s32);
void func_02051338(s32, s32, s32, u8 *, s32);
s32 func_0204e230(s32, s32, s32, s32);
s32 func_02064644(u8 *, s32);
u8 **func_02046880(s32, s32, s32);
u8 *func_0204688c(s32, s32, s32);
void func_02017768(u8 *, s32);
void func_02049b00(u8 *, s32);
void func_02016708(u8 *, void *);
void func_02017380(u8 *, W, W, W, s32);
s32 func_0204d1a0(u8 *);
s32 func_02088254(u32, s32);
void func_020165bc(u8 *, s32);
void func_0203cdd4(s32);

void func_ov005_0214a1cc(Menu *o) {
    struct {
        H h30;
        H h32;
        s32 v34[2];
        W a, b, c, d;
        s32 v4c[2];
        HH hh1;
        B4 bb1;
        HH hh2;
        B4 bb2;
    } fr;
    u8 *pp;
    u16 hv;
    s32 i;
    u8 *objB;
    u8 *objA;
    Def *def;
    s32 x, y;
    s16 rx, ry, rw, rh;
    s32 d;
    u8 *b;
    s32 w;
    u32 c;
    u32 n;
    u32 k;
    u32 s;
    u32 m;
    u8 e;
    u8 *p;

    func_0203cfb0(0);
    func_0203cec4(0x1000);
    func_0203d208(3, data_ov005_0214aabc);
    pp                = (u8 *) &fr.bb1;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh1;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e23c(3, 0x1808, 1, 0, 0, 0, fr.hh1, fr.bb1, 0);
    func_0203d208(2, data_ov005_0214aab8);
    pp                = (u8 *) &fr.bb2;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh2;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e23c(2, 0x1806, 1, 0, 0, 0, fr.hh2, fr.bb2, 0);
    hv       = data_ov005_0214aac0.v;
    fr.h30.v = hv;
    fr.h32.v = hv;
    func_0203d208(0, fr.h32);
    func_0203cc08(0, 0);
    func_02051b80(fr.h32);
    func_02051a50(3, 0, 0);
    func_02051338(1, 0x30, 0xd, func_02052258(0x987), 1);

    o->count = 0;
    if (*(s32 *) (data_0213d7b0 + 0xa4) != -1) {
        for (i = 0; i < 3; i++) {
            if (func_0204e230(data_0213d868, 2, *(s32 *) (data_0213d7b0 + 0xa4), i) != 0) {
                o->list[o->count++] = i;
            }
        }
    }
    for (i = 3; data_ov005_0214abbc[i].a != 0x2a; i++) {
        if (data_ov005_0214abbc[i].b == 0x58 || func_02064644(data_0213e434, data_ov005_0214abbc[i].b) != 0) {
            o->list[o->count++] = i;
        }
    }
    if (o->count >= 5) {
        o->shown = 5;
    } else {
        o->shown = o->count;
    }
    o->objs = func_02046880(0x20, 0, 4);
    def     = data_ov005_0214aae4;
    for (i = 0; i < 8; def++, i++) {
        if (i < 5) {
            if (i < o->shown) {
                objA = func_0204688c(0x90, 0, 4);
                if (objA != NULL) {
                    func_02017768(objA, 0);
                    *(u8 **) objA = data_ov005_0214ac34;
                    objA[0x8d]    = 0;
                    objA[0x8e]    = 0;
                }
                o->objs[i] = objA;
            } else {
                o->objs[i] = NULL;
                continue;
            }
        } else {
            objB = func_0204688c(0x90, 0, 4);
            if (objB != NULL) {
                func_02017768(objB, 0);
                *(u8 **) objB = data_ov005_0214ac80;
                objB[0x8d]    = 0;
            }
            o->objs[i] = objB;
        }
        func_02049b00(o->objs[i], 1);
        func_02016708(o->objs[i], def);
        x                            = data_ov005_0214aad4[i].a << 12;
        fr.v34[0]                    = x;
        fr.v4c[0]                    = x;
        *(s32 *) (o->objs[i] + 0x50) = x;
        y                            = data_ov005_0214aad4[i].b << 12;
        fr.v34[1]                    = y;
        fr.v4c[1]                    = y;
        *(s32 *) (o->objs[i] + 0x54) = y;
        rx                           = data_ov005_0214ab24[i].x;
        ry                           = data_ov005_0214ab24[i].y;
        rw                           = data_ov005_0214ab24[i].w;
        rh                           = data_ov005_0214ab24[i].h;
        d                            = (ry + rh) << 12;
        fr.d.v                       = d;
        fr.c.v                       = (rx + rw) << 12;
        fr.b.v                       = ry << 12;
        fr.a.v                       = rx << 12;
        func_02017380(o->objs[i], fr.a, fr.b, fr.c, d);
    }

    w = *(s32 *) (data_0213e580 + 0xf4);
    b = data_0213e434;
    c = b[w + 0x449c];
    if (c == 0x2a) {
        c = func_02088254(w, func_0204d1a0(b + 0x47f0));
    }
    if (c != 0x2a) {
        n = o->count;
        for (k = 0; k < n; k++) {
            if (c == data_ov005_0214abbc[o->list[k]].a) {
                o->sel = k;
                s      = o->sel;
                if (s - o->off < o->shown) {
                    o->objs[s - o->off][0x8e] = 1;
                    o->objs[s - o->off][0x8d] = 1;
                    func_020165bc(o->objs[s - o->off], 4);
                }
                break;
            }
        }
    } else {
        o->sel = 0xff;
    }
    func_0203cdd4(0);
    func_02051b80(fr.h30);
    func_02051a50(3, 0, 0);
    for (m = 0; m < o->shown; m++) {
        e = o->list[o->off + m];
        if (data_ov005_0214abbc[e].a > 0x2a) {
            p = data_0213e434 + 0x46ac + (data_ov005_0214abbc[e].a - 0x2b) * 16;
        } else {
            p = func_02052258(data_ov005_0214abbc[e].c);
        }
        func_02051338(0x40 + m * 0x30, data_ov005_0214aac8[m].a, data_ov005_0214aac8[m].b, p, 0);
    }
}
