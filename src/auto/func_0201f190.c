/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u16 a[7];
} H7;
typedef struct {
    H7 h;
    u16 pad;
} H8;
typedef struct {
    u8 p0[4];
    u8 *f4;
    u8 p8[0x2c];
    u8 f34;
    u8 p35[3];
    s32 f38;
    u8 p3c[8];
    s32 f44;
} Obj;
typedef struct {
    u8 p0[0xf4];
    s32 f_f4;
    u8 pf8[4];
    s32 f_fc;
} Sc;
typedef struct {
    u16 a;
    u8 b;
    u8 pad;
    s32 c, d, e, f;
    u8 g;
} Cp;
void func_01ffac40(u8 *, Obj *);
s32 func_01ffaf28(u8 *, s32, Obj *);
s32 func_01ffaf60(u8 *, s32, s32);
void func_02010c28(void *);
void func_020117d8(u8 *, s32, u8 *, Obj *);
void func_020117e8(u8 *, s32, u8 *, Obj *);
void func_02018acc(u8 *);
void func_02018af8(u8 *, s32, u8 *, s32);
void func_0201b038(u8 *);
void func_0201d124(u8 *);
void func_0201e97c(Obj *);
s32 func_0201ecf8(Obj *, s32);
s32 func_0201ee38(Obj *, s32);
s32 func_0201ef68(Obj *, s32);
s32 func_0201f768(Obj *, s32);
void func_020272e4(u8 *);
void func_02027db4(u8 *);
s32 func_0204c928(s32);
s32 func_0204cbb4(s32, s32);
s32 func_020827a4(u8 *, s32);
void func_02084cf8(s32);
void func_02088610(u8 *, u8 *, s32, u16, s32);
void func_020b9154(u8 *);
void func_020d5680(s32, u8 *);
extern s32 data_0211d790[];
extern H7 data_021305d0;
extern u8 *data_0213e434;
extern Sc *data_0213e580;

s32 func_0201f190(Obj *a0, s32 code, s32 a2) {
    u8 b4[0x28];
    u8 b2c[0x18];
    u8 b44[0x28];
    u8 b6c[0x14];
    Cp b80;
    H8 b98;
    u8 ba8[0x40];
    u8 *g;
    s32 idx, r6, b;
    u8 *q, *pp;
    switch (code) {
        case 3:
            if (a0->f34 == 0 && a0->f38 == 0) {
                func_01ffac40(a0->f4 + 0xe0, a0);
                func_0201b038(b4);
                func_020117d8(a0->f4, 10, b4, a0);
                a0->f34 = 1;
                func_02018acc(b4);
            } else {
                if (func_01ffaf28(a0->f4 + 0xe0, 3, a0) == 0) {
                    func_02018af8((u8 *) a2 + 0x128, 3, 0, 2);
                }
            }
            return 0;
        case 4:
            return 0;
        case 8:
            if (*(u16 *) ((u8 *) a2 + 0xc) == 1) {
                func_020272e4(b2c);
                func_01ffac40(a0->f4 + 0xe0, a0);
                func_020b9154(a0->f4 + 0x14c);
                *(s32 *) (b2c + 0x10) = 0;
                *(s32 *) (b2c + 0x14) = 0;
                func_020117e8(a0->f4, 0xd, b2c, a0);
                func_02018acc(b2c);
            }
            return 0;
        case 0xb:
            return func_0201ee38(a0, a2);
        case 0xd:
            return func_0201ef68(a0, a2);
        case 0xa:
            func_02018af8((u8 *) a2 + 0x128, 0xc, a0->f4, 2);
            return 0;
        case 5:
            a0->f38 = 0x64;
            return 0;
        case 0x1e:
            if (func_01ffaf28(a0->f4 + 0xe0, 0x18, 0) != 0) {
                return 0;
            }
            func_01ffac40(a0->f4 + 0xe0, a0);
            func_0201b038(b44);
            func_020117d8(a0->f4, 10, b44, a0);
            func_02027db4(b6c);
            *(s32 *) (b6c + 0x10) = a2;
            func_020117e8(a0->f4, 0x17, b6c, a0);
            func_02018acc(b6c);
            func_02018acc(b44);
            return 0;
        case 0x1f:
            return func_0201ecf8(a0, a2);
        case 0xe:
            b80.a = ((Cp *) a2)->a;
            b80.b = ((Cp *) a2)->b;
            b80.c = ((Cp *) a2)->c;
            b80.d = ((Cp *) a2)->d;
            b80.e = ((Cp *) a2)->e;
            b80.f = ((Cp *) a2)->f;
            b80.g = ((Cp *) a2)->g;
            func_020117e8(a0->f4, 0x20, (u8 *) &b80, a0);
            a0->f34 = 1;
            func_02018acc((u8 *) &b80);
            return 0;
        case 0x5f:
            b98.h = data_021305d0;
            if (func_01ffaf60(a0->f4 + 0xe0, 3, 0) == 0) {
                r6 = b98.h.a[a2];
                if (r6 != 0x135) {
                    func_0201d124(ba8);
                    *(u16 *) (ba8 + 0x30) = r6;
                    func_020117e8(a0->f4, 3, ba8, a0);
                    func_02018acc(ba8);
                }
                func_02088610(a0->f4 + 0x214, a0->f4, 0, (u16) a2, 0x3c);
                q = a0->f4;
                func_020d5680(func_020827a4(data_0213e434 + 0x21dc + *(u16 *) (q + 0xa) * 0x2c, a2 + 4), q + 0x78);
            }
            return 2;
        case 0x57:
            return func_0201f768(a0, a2);
        case 0x58:
            a0->f44 = a2;
            func_01ffac40(a0->f4 + 0xe0, a0);
            func_0201e97c(a0);
            return 0;
        case 0x5e:
            if (func_0204c928(0x5a) != 0) {
                idx                 = *(u16 *) (a0->f4 + 0xa);
                g                   = data_0213e434 + data_0213e580->f_f4;
                (g + 0x4000)[0x49c] = data_0211d790[idx];
            } else if (func_0204c928(0x5a) != 0) {
                r6                                   = data_0213e580->f_f4;
                b                                    = func_0204cbb4(0, 3);
                (data_0213e434 + r6 + 0x4000)[0x49c] = b;
                r6 = (*(volatile __typeof__(((Sc *) 0)->f_f4) *) ((u8 *) ((data_0213e580)) + 0xf4));
                g  = data_0213e434;
                q  = g + 0x449c;
                b  = q[r6];
                pp = q + r6;
                if ((g + b * 16 + 0x4000)[0x6bb] != 0) {
                    *pp = b + 0x2a;
                } else {
                    *pp = data_0211d790[*(u16 *) (a0->f4 + 0xa)];
                }
            } else {
                r6                                   = data_0213e580->f_f4;
                b                                    = func_0204cbb4(1, 0x13);
                (data_0213e434 + r6 + 0x4000)[0x49c] = b;
            }
            func_02084cf8(data_0213e580->f_fc);
            return 0;
        case 0x26:
            func_02010c28((void *) a2);
            return 2;
        default:
            return 0;
    }
}
