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

extern u8 data_0213d290[];
extern s32 data_0213d348;
extern u8 *data_0213df5c;
extern u8 *data_0213e0a8;
extern H data_ov005_0214a5d8;
extern H data_ov005_0214a5dc;
extern H data_ov005_0214a5e0;
extern P2 data_ov005_0214a5e8[];
extern P2 data_ov005_0214a5f4[];
extern Def data_ov005_0214a604[];
extern Rc data_ov005_0214a644[];
extern Ent data_ov005_0214a6dc[];
extern u8 data_ov005_0214a754[];
extern u8 data_ov005_0214a7a0[];

void func_0203cfe4(s32);
void func_0203cef8(s32);
void func_0203d23c(s32, H);
void func_0203e270(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void func_0203cc3c(s32, s32);
void func_02051dbc(H);
void func_02051b54(s32, s32, s32);
u8 *func_020524a8(s32);
void func_0205134c(s32, s32, s32, u8 *, s32);
s32 func_0204e1cc(s32, s32, s32, s32);
s32 func_020646f8(u8 *, s32);
u8 **func_02046894(s32, s32, s32);
u8 *func_020468a0(s32, s32, s32);
void func_02017760(u8 *, s32);
void func_02049b14(u8 *, s32);
void func_02016700(u8 *, void *);
void func_02017378(u8 *, W, W, W, s32);
s32 func_0204d13c(u8 *);
s32 func_02088134(u32, s32);
void func_020165b4(u8 *, s32);
void func_0203ce08(s32);

void func_ov005_02149cec(Menu *o) {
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

    func_0203cfe4(0);
    func_0203cef8(0x1000);
    func_0203d23c(3, data_ov005_0214a5dc);
    pp                = (u8 *) &fr.bb1;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh1;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e270(3, 0x1808, 1, 0, 0, 0, fr.hh1, fr.bb1, 0);
    func_0203d23c(2, data_ov005_0214a5d8);
    pp                = (u8 *) &fr.bb2;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh2;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e270(2, 0x1806, 1, 0, 0, 0, fr.hh2, fr.bb2, 0);
    hv       = data_ov005_0214a5e0.v;
    fr.h30.v = hv;
    fr.h32.v = hv;
    func_0203d23c(0, fr.h32);
    func_0203cc3c(0, 0);
    func_02051dbc(fr.h32);
    func_02051b54(3, 0, 0);
    func_0205134c(1, 0x30, 0xd, func_020524a8(0x987), 1);

    o->count = 0;
    if (*(s32 *) (data_0213d290 + 0xa4) != -1) {
        for (i = 0; i < 3; i++) {
            if (func_0204e1cc(data_0213d348, 2, *(s32 *) (data_0213d290 + 0xa4), i) != 0) {
                o->list[o->count++] = i;
            }
        }
    }
    for (i = 3; data_ov005_0214a6dc[i].a != 0x2a; i++) {
        if (data_ov005_0214a6dc[i].b == 0x58 || func_020646f8(data_0213df5c, data_ov005_0214a6dc[i].b) != 0) {
            o->list[o->count++] = i;
        }
    }
    if (o->count >= 5) {
        o->shown = 5;
    } else {
        o->shown = o->count;
    }
    o->objs = func_02046894(0x20, 0, 4);
    def     = data_ov005_0214a604;
    for (i = 0; i < 8; def++, i++) {
        if (i < 5) {
            if (i < o->shown) {
                objA = func_020468a0(0x90, 0, 4);
                if (objA != NULL) {
                    func_02017760(objA, 0);
                    *(u8 **) objA = data_ov005_0214a754;
                    objA[0x8d]    = 0;
                    objA[0x8e]    = 0;
                }
                o->objs[i] = objA;
            } else {
                o->objs[i] = NULL;
                continue;
            }
        } else {
            objB = func_020468a0(0x90, 0, 4);
            if (objB != NULL) {
                func_02017760(objB, 0);
                *(u8 **) objB = data_ov005_0214a7a0;
                objB[0x8d]    = 0;
            }
            o->objs[i] = objB;
        }
        func_02049b14(o->objs[i], 1);
        func_02016700(o->objs[i], def);
        x                            = data_ov005_0214a5f4[i].a << 12;
        fr.v34[0]                    = x;
        fr.v4c[0]                    = x;
        *(s32 *) (o->objs[i] + 0x50) = x;
        y                            = data_ov005_0214a5f4[i].b << 12;
        fr.v34[1]                    = y;
        fr.v4c[1]                    = y;
        *(s32 *) (o->objs[i] + 0x54) = y;
        rx                           = data_ov005_0214a644[i].x;
        ry                           = data_ov005_0214a644[i].y;
        rw                           = data_ov005_0214a644[i].w;
        rh                           = data_ov005_0214a644[i].h;
        d                            = (ry + rh) << 12;
        fr.d.v                       = d;
        fr.c.v                       = (rx + rw) << 12;
        fr.b.v                       = ry << 12;
        fr.a.v                       = rx << 12;
        func_02017378(o->objs[i], fr.a, fr.b, fr.c, d);
    }

    w = *(s32 *) (data_0213e0a8 + 0xf4);
    b = data_0213df5c;
    c = b[w + 0x44a4];
    if (c == 0x2a) {
        c = func_02088134(w, func_0204d13c(b + 0x47f8));
    }
    if (c != 0x2a) {
        n = o->count;
        for (k = 0; k < n; k++) {
            if (c == data_ov005_0214a6dc[o->list[k]].a) {
                o->sel = k;
                s      = o->sel;
                if (s - o->off < o->shown) {
                    o->objs[s - o->off][0x8e] = 1;
                    o->objs[s - o->off][0x8d] = 1;
                    func_020165b4(o->objs[s - o->off], 4);
                }
                break;
            }
        }
    } else {
        o->sel = 0xff;
    }
    func_0203ce08(0);
    func_02051dbc(fr.h30);
    func_02051b54(3, 0, 0);
    for (m = 0; m < o->shown; m++) {
        e = o->list[o->off + m];
        if (data_ov005_0214a6dc[e].a > 0x2a) {
            p = data_0213df5c + 0x46b4 + (data_ov005_0214a6dc[e].a - 0x2b) * 16;
        } else {
            p = func_020524a8(data_ov005_0214a6dc[e].c);
        }
        func_0205134c(0x40 + m * 0x30, data_ov005_0214a5e8[m].a, data_ov005_0214a5e8[m].b, p, 0);
    }
}
