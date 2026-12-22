/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
};

struct W3 {
    s32 w[3];
};

struct Obj {
    u8 pad0[0x44];
    s32 f44;
    s32 f48;
    u8 f4c;
    u8 f4d;
    u16 f4e;
    u16 f50;
};

struct Q {
    u8 pad[0x78];
    s32 x;
    s32 y;
    s32 z;
};

struct G1 {
    u8 pad[0xf4];
    s32 ff4;
    Q *q;
};

struct Cam {
    u8 pad[8];
    s32 f8;
};

extern "C" {
extern u8 *data_0213e434;
extern G1 *data_0213e580;
extern Cam data_02139fb4;
extern Fx32 data_0213e584;
extern s32 data_0213e568;

s32 func_0204ca70(s32);
s32 func_020d5680(s32, void *);
s32 func_0204cbb4(s32, s32);
s32 func_020644b8(void *);
s32 func_020d59bc(s32);
u8 func_02063ea8(void *, s32);
void func_0208ab54(void *, u8, Fx32);
void func_020d5604(s32);
void func_020d4edc(s32, s32);
void func_0208a13c(void *);

void func_02076230(Obj *o, s32 flag) {
    Fx32 s;
    u8 f[0x114];
    s32 k;
    s32 id1;
    s32 id2;
    s32 vol;
    s32 m;
    s32 t;
    s32 x;
    s32 z;
    u8 *g;
    u8 a;
    u32 h;

    if (o->f4d != 0) {
        m                   = data_0213e580->ff4;
        *(s32 *) (f + 0xa4) = 0;
        *(s32 *) (f + 0xa8) = 0;
        *(s32 *) (f + 0xac) = 0;
        s.v                 = 0xcc;
        *(W3 *) (f + 0xb0)  = *(W3 *) (data_0213e434 + 0x4800);
        id1                 = 0x2a0;
        id2                 = id1;
        k                   = 1;
        vol                 = 0x40;
        switch (m) {
            case 7:
                id1 = 0x12;
                break;
            case 9:
                if (*(u32 *) (f + 0xb0) > 7 && *(u32 *) (f + 0xb0) < 20) {
                    k = 6;
                }
                break;
            case 11:
                id1 = 0xef;
                vol = 0x1c;
                break;
            case 21:
                *(s32 *) (f + 0xec) = 0;
                *(s32 *) (f + 0xf0) = 0x6000;
                *(s32 *) (f + 0xf4) = -0x23000;
                *(s32 *) (f + 0xa4) = 0;
                *(s32 *) (f + 0x80) = 0x6000;
                *(s32 *) (f + 0xa8) = 0x6000;
                *(s32 *) (f + 0x84) = -0x23000;
                *(s32 *) (f + 0xac) = -0x23000;
                id1                 = 0xbe;
                vol                 = 0xc;
                id2                 = 0x1d;
                break;
            case 10:
                id1 = 0x16;
                k   = 0xb;
                break;
            case 19:
                *(s32 *) (f + 0xf8)  = -0x46000;
                *(s32 *) (f + 0xfc)  = 0;
                *(s32 *) (f + 0x100) = -0x5f000;
                *(s32 *) (f + 0xa4)  = -0x46000;
                *(s32 *) (f + 0x88)  = 0;
                *(s32 *) (f + 0xa8)  = 0;
                *(s32 *) (f + 0x8c)  = -0x5f000;
                *(s32 *) (f + 0xac)  = -0x5f000;
                id2                  = 0xbe;
                break;
            case 15:
                id1 = 0x17;
                break;
            case 2:
                *(s32 *) (f + 0x104) = 0;
                *(s32 *) (f + 0x108) = 0;
                *(s32 *) (f + 0x10c) = -0x91000;
                *(s32 *) (f + 0xa4)  = 0;
                *(s32 *) (f + 0x90)  = 0;
                *(s32 *) (f + 0xa8)  = 0;
                *(s32 *) (f + 0x94)  = -0x91000;
                *(s32 *) (f + 0xac)  = -0x91000;
                id2                  = 0xd6;
                break;
            case 24:
                if (func_0204ca70(0xd2) == 0) {
                    s32 *p;
                    *(s32 *) (f + 0xbc) = 0xa000;
                    *(s32 *) (f + 0xc0) = 0;
                    *(s32 *) (f + 0xc4) = -0xe000;
                    p                   = (s32 *) (f + 0xc8);
                    p[0]                = -0xc000;
                    p[1]                = 0;
                    p[2]                = -0xa000;
                    func_020d5680(0xd, f + 0xbc + func_0204ca70(k) * 12);
                }
                break;
            case 4:
                if (func_0204ca70(0xd2) == 0) {
                    *(s32 *) (f + 0xd4) = 0;
                    *(s32 *) (f + 0xd8) = 0;
                    *(s32 *) (f + 0xdc) = 0;
                    t                   = func_0204cbb4(-15, 30) << 12;
                    *(s32 *) (f + 0x0)  = t;
                    *(s32 *) (f + 0x40) = t;
                    *(s32 *) (f + 0xd4) = t;
                    t                   = func_0204cbb4(-30, 15) << 12;
                    *(s32 *) (f + 0x4)  = t;
                    *(s32 *) (f + 0x44) = t;
                    *(s32 *) (f + 0xdc) = t;
                    func_020d5680(0xe, f + 0xd4);
                }
                break;
            case 0:
                if (func_0204ca70(0xd2) == 0) {
                    *(s32 *) (f + 0xe0) = 0;
                    *(s32 *) (f + 0xe4) = 0;
                    *(s32 *) (f + 0xe8) = 0;
                    t                   = func_0204cbb4(-30, 30) << 12;
                    *(s32 *) (f + 0x8)  = t;
                    *(s32 *) (f + 0x48) = t;
                    *(s32 *) (f + 0xe0) = t;
                    t                   = func_0204cbb4(-5, 5) << 12;
                    *(s32 *) (f + 0xc)  = t;
                    *(s32 *) (f + 0x4c) = t;
                    *(s32 *) (f + 0xe4) = t;
                    t                   = func_0204cbb4(-30, 30) << 12;
                    *(s32 *) (f + 0x10) = t;
                    *(s32 *) (f + 0x50) = t;
                    *(s32 *) (f + 0xe8) = t;
                    func_020d5680(0xb, f + 0xe0);
                }
                break;
        }
        if (m == 5 || m == 9 || m == 19) {
            h = *(u32 *) (f + 0xb0);
            if (h < 6 || h >= 21) {
                id1 = 0x1a;
            } else {
                id1 = 8;
            }
            h = *(volatile u32 *) (f + 0xb0);
            if (h >= 5 && h < 7) {
                k = 5;
            }
        }
        if (func_020644b8(data_0213e434) != 0 && m != 0 && m != 21 && m != 11 && m != 10 && m != 7 && m != 3 && m != 26 &&
            m != 16 && m != 32) {
            if (m == 20) {
                *(s32 *) (f + 0x14) = -0x18000;
                *(s32 *) (f + 0x54) = -0x18000;
                if (data_02139fb4.f8 < -0x18000) {
                    id1 = 0xec;
                    k   = 2;
                } else {
                    id1 = 0xed;
                }
                s = data_0213e584;
            } else if (m == 9 || m == 5 || m == 19) {
                k   = 2;
                id1 = 0xec;
            } else {
                id1 = 0xed;
            }
            if (func_0204ca70(0x708) == 0) {
                func_020d59bc(0x10a);
            }
        }
        g = data_0213e434;
        if (*(s32 *) (g + 0x44c0) <= 0 && m != 2 && m != 5 && m != 6 && m != 9 && m != 14 && m != 19 && m != 20 && m != 24 &&
            m != 25 && m != 28 && m != 30) {
            k = 10;
            if (id1 == 0xef) {
                id1 = 0x2a0;
            }
        }
        if (func_02063ea8(g + 0x4620, m) != 0) {
            k   = 8;
            id1 = 0x15;
        }
        g = data_0213e434;
        a = g[0x4651];
        if (a != 0) {
            if (a != 2) {
                k                   = a;
                t                   = *(s32 *) (g + 0x4654);
                *(s32 *) (f + 0x58) = t;
                s.v                 = t;
            }
        } else {
            a = g[0x4650];
            if (a != 0 && a != 2) {
                k = a;
            }
        }
        if (m == 9) {
            s32 *pos            = &data_0213e580->q->x;
            x                   = pos[0];
            *(s32 *) (f + 0x9c) = x;
            z                   = pos[2];
            *(s32 *) (f + 0xa0) = z;
            if ((*(s32 *) (f + 0x18) = 0x104000, *(s32 *) (f + 0x5c) = 0x104000, x > *(s32 *) (f + 0x5c)) ||
                (*(s32 *) (f + 0x1c) = (s32) 0xffe7a000, *(s32 *) (f + 0x60) = (s32) 0xffe7a000, x < (s32) 0xffe7a000) ||
                (*(s32 *) (f + 0x20) = 0x23a000, *(s32 *) (f + 0x64) = 0x23a000, z > 0x23a000) ||
                (*(s32 *) (f + 0x24) = (s32) 0xfd8f1000, *(s32 *) (f + 0x68) = (s32) 0xfd8f1000, z < (s32) 0xfd8f1000)) {
                if (k != 2) {
                    *(s32 *) (f + 0x2c)   = 0x4000;
                    *(s32 *) (f + 0x98)   = 0x4000;
                    t                     = (s32) (((s64) data_0213e568 * *(s32 *) (f + 0x98) + 0x800) >> 12);
                    *(s32 *) (f + 0x28)   = t;
                    *(s32 *) (f + 0x6c)   = t;
                    *(s32 *) (g + 0x2170) = t;
                    id1                   = 0x25a;
                    k                     = 4;
                    goto done;
                }
            }
            x = *(s32 *) (f + 0x9c);
            if ((*(s32 *) (f + 0x30) = 0xe1000, *(s32 *) (f + 0x70) = 0xe1000, x > *(s32 *) (f + 0x70)) ||
                (*(s32 *) (f + 0x34) = -0xff000, *(s32 *) (f + 0x74) = -0xff000, x < -0xff000) ||
                (z = *(s32 *) (f + 0xa0), *(s32 *) (f + 0x38) = 0x1f9000, *(s32 *) (f + 0x78) = 0x1f9000, z > 0x1f9000) ||
                (*(s32 *) (f + 0x3c) = (s32) 0xfd8f1000, *(s32 *) (f + 0x7c) = (s32) 0xfd8f1000, z < (s32) 0xfd8f1000)) {
                id1 = 0x25a;
                k   = 3;
            }
        }
    done:
        if (flag != 0) {
            s = data_0213e584;
        }
        func_0208ab54(data_0213e434 + 0x4648, k, s);
        if (id1 != o->f4e) {
            func_020d5604(o->f44);
            o->f44 = -1;
            o->f4e = 0x2a0;
            if (id1 != 0x2a0) {
                o->f4e = id1;
                o->f44 = func_020d59bc(o->f4e);
                func_020d4edc(o->f44, vol);
            }
        }
        if (id2 != o->f50) {
            func_020d5604(o->f48);
            o->f48 = -1;
            o->f50 = 0x2a0;
            if (id2 != 0x2a0) {
                o->f50 = id2;
                o->f48 = func_020d5680(o->f50, f + 0xa4);
            }
        }
    }
    func_0208a13c(data_0213e434 + 0x4648);
}
}
