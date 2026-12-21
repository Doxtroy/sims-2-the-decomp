/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_0201e774(void *);
void func_020117d8(void *, s32, void *, s32);
void func_020828ac(void *, s32, s32);
void func_02018acc(void *);
void func_01ffac40(void *, void *);
void func_0201d124(void *);
void func_020117e8(void *, s32, void *, void *);
void func_0201a49c(void *);
s32 func_02021fd4(void *, s32);
extern u8 *data_0213e434;
extern u8 *data_0213e580;

s32 func_02021ac4(u8 *a) {
    u8 F[0xe4];
    u8 *o;
    u8 *p;
    s32 *pv;
    u8 *t;
    s32 *tv;
    s32 r;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 rx;
    s32 ry;
    s32 rz;
    s32 v;

    if (*(u8 *) (a + 0x40) == 0) {
        o = *(u8 **) (a + 0x44);
        if (o != NULL) {
            func_0201e774(F + 0xc4);
            func_020117d8(o, 5, F + 0xc4, 0);
            func_020828ac(data_0213e434 + 0x21dc + *(u16 *) (o + 0xa) * 0x2c, 3, 0);
            func_02018acc(F + 0xc4);
            *(u8 **) (a + 0x44) = NULL;
        }
        *(u8 *) (a + 0x3e) = 1;
        func_01ffac40(*(u8 **) (a + 4) + 0xe0, a);
        func_0201d124(F + 0x44);
        *(u16 *) (F + 0x74) = 0x77;
        func_020117e8(*(u8 **) (a + 4), 3, F + 0x44, a);
        func_0201a49c(F + 0x80);
        *(u8 *) (F + 0xa7)  = 0;
        *(s32 *) (F + 0x0)  = 0x2000;
        *(s32 *) (F + 0x8)  = 0x2000;
        r                   = (s32) (((s64) * (s32 *) (F + 0xa0) * *(s32 *) (F + 0x8) + 0x800) >> 12);
        *(u16 *) (F + 0xa8) = 0x3f;
        *(s32 *) (F + 0xc)  = r;
        *(s32 *) (F + 0x14) = r;
        *(s32 *) (F + 0xa0) = r;
        p                   = *(u8 **) (a + 4);
        pv                  = (s32 *) (p + 0x78);
        t                   = *(u8 **) (data_0213e580 + 0xf8);
        tv                  = (s32 *) (t + 0x78);
        z                   = pv[2];
        *(s32 *) (F + 0x2c) = z;
        y                   = pv[1];
        *(s32 *) (F + 0x30) = y;
        x                   = pv[0];
        *(s32 *) (F + 0x34) = x;
        dx                  = tv[0] - x;
        *(s32 *) (F + 0xac) = dx;
        dy                  = tv[1] - y;
        *(s32 *) (F + 0xb0) = dy;
        dz                  = tv[2] - z;
        *(s32 *) (F + 0xb4) = dz;
        *(s32 *) (F + 0x38) = dz;
        *(s32 *) (F + 0x3c) = dy;
        *(s32 *) (F + 0x40) = dx;
        rx                  = *(s32 *) (p + 0x78) - dx;
        *(s32 *) (F + 0xb8) = rx;
        ry                  = pv[1] - dy;
        *(s32 *) (F + 0xbc) = ry;
        rz                  = pv[2] - dz;
        *(s32 *) (F + 0x90) = rx;
        *(s32 *) (F + 0x18) = ry;
        *(s32 *) (F + 0x94) = ry;
        *(s32 *) (F + 0x4)  = 0x4000;
        *(s32 *) (F + 0x10) = 0x4000;
        *(s32 *) (F + 0x9c) = 0x4000;
        *(s32 *) (F + 0xc0) = rz;
        *(s32 *) (F + 0x1c) = rz;
        *(s32 *) (F + 0x98) = rz;
        func_020117e8(*(u8 **) (a + 4), 6, F + 0x80, a);
        v                   = *(s32 *) (F + 0x90);
        *(s32 *) (F + 0x20) = v;
        *(s32 *) (a + 0x30) = v;
        v                   = *(s32 *) (F + 0x94);
        *(s32 *) (F + 0x24) = v;
        *(s32 *) (a + 0x34) = v;
        v                   = *(s32 *) (F + 0x98);
        *(s32 *) (F + 0x28) = v;
        *(s32 *) (a + 0x38) = v;
        *(u16 *) (F + 0x74) = 0x77;
        *(s32 *) (F + 0x54) = func_02021fd4(a, 5);
        func_020117e8(*(u8 **) (a + 4), 3, F + 0x44, a);
        func_02018acc(F + 0x80);
        func_02018acc(F + 0x44);
    }
    return 0;
}
