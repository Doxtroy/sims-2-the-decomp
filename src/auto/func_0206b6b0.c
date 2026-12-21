/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W;

typedef struct {
    u8 pad0[0xc];
    u8 *xc;
    u8 pad10[0x18 - 0x10];
    s32 q[9];
    s32 head;
    s32 count;
    u8 *a[5];
    u8 *b;
    u8 *c[4];
    u8 *d[4];
    s32 x7c;
    u8 pad80[0x300 - 0x80];
    u8 **x300;
    u8 pad304[0x311 - 0x304];
    u8 x311;
    u8 pad312[2];
    s32 x314;
    u8 pad318[4];
    u8 x31c;
    u8 x31d;
} Obj;

typedef struct {
    u8 *(**vt)(void *);
} VObj;

extern u8 data_0211f8b8[];
extern u8 data_0211f8c0[];
extern u8 data_0211f8d8[];
extern u8 data_021321e8[];
extern u8 data_0211f8e0[];

u8 *func_0204688c(s32, s32, s32);
u8 *func_020170c4(u8 *, s32);
void func_02016708(u8 *, void *);
void func_02017768(u8 *, u16);
void func_02017380(u8 *, W, W, W, W);
s32 func_020f5cc0(s32, s32);
void func_02051a50(s32, s32, s32);
void func_0203cc08(s32, s32);
void func_0203c3a4(s32, s32, s32);
void func_0206a448(void *);
void func_02067698(void *, u16, u16);

void func_0206b6b0(Obj *o) {
    u8 F[0x3c];
    u8 *q;
    s32 i;
    u8 *e;
    s32 x;
    s32 m;
    s32 j;
    u8 **p;
    u8 *r;
    s32 t;

    q                   = o->xc;
    *(s32 *) (q + 0xd4) = 0x38;
    *(s32 *) (q + 0xd8) = 0x28;
    *(s32 *) (q + 0xdc) = 0x3b;
    *(s32 *) (q + 0xe0) = 0x2b;
    *(s32 *) (F + 0x0c) = 0xa7000;
    for (i = 0; i < 5; i++) {
        e = func_0204688c(0x74, 0, 4);
        if (e != NULL) {
            e = func_020170c4(e, (u16) i);
        }
        o->a[i]                   = e;
        *(u32 *) (o->a[i] + 0x14) = (*(u32 *) (o->a[i] + 0x14) & ~0xf000) | 0x5000;
        *(u32 *) (o->a[i] + 0x14) = (*(u32 *) (o->a[i] + 0x14) & ~0xc00) | 0xc00;
        *(u32 *) (o->a[i] + 0x10) &= ~0xc00;
        *(u32 *) (o->a[i] + 0x10) &= ~0x2000;
        *(u32 *) (o->a[i] + 4) |= 1;
        o->a[i][0x49] |= 1;
        o->a[i][0x4a] = 1;
        func_02016708(o->a[i], data_0211f8b8);
        x                   = (i - 2) << 12;
        *(s32 *) (F + 0x08) = x;
        *(s32 *) (F + 0x30) = x;
        x                   = ((s64) x * 0x22000 + 0x800) >> 12;
        *(s32 *) (F + 0x04) = x;
        *(s32 *) (F + 0x34) = x;
        x += 0x58000;
        *(s32 *) (F + 0x00)       = x;
        *(s32 *) (F + 0x14)       = x;
        *(s32 *) (o->a[i] + 0x50) = x;
        t                         = *(s32 *) (F + 0x0c);
        *(s32 *) (F + 0x18)       = t;
        *(s32 *) (o->a[i] + 0x54) = t;
    }
    e = func_0204688c(0x74, 0, 4);
    if (e != NULL) {
        e = func_020170c4(e, 0);
    }
    o->b                   = e;
    *(u32 *) (o->b + 0x14) = (*(u32 *) (o->b + 0x14) & ~0xf000) | 0x6000;
    *(u32 *) (o->b + 0x14) = (*(u32 *) (o->b + 0x14) & ~0xc00) | 0x400;
    *(u32 *) (o->b + 0x10) &= ~0xc00;
    *(u32 *) (o->b + 0x10) &= ~0x2000;
    func_02016708(o->b, data_0211f8c0);
    *(s32 *) (F + 0x10)    = 0xa7000;
    *(s32 *) (F + 0x1c)    = 0xa7000;
    *(s32 *) (o->b + 0x54) = 0xa7000;
    *(u32 *) (o->b + 4) &= ~1;
    for (m = 0; m < 4; m++) {
        e = func_0204688c(0x74, 0, 4);
        if (e != NULL) {
            e = func_020170c4(e, (u16) m);
        }
        o->c[m]                   = e;
        *(u32 *) (o->c[m] + 0x14) = (*(u32 *) (o->c[m] + 0x14) & ~0xf000) | 0x5000;
        *(u32 *) (o->c[m] + 0x14) = (*(u32 *) (o->c[m] + 0x14) & ~0xc00) | 0x400;
        *(u32 *) (o->c[m] + 0x10) &= ~0xc00;
        *(u32 *) (o->c[m] + 0x10) &= ~0x2000;
        o->c[m][0x49] |= 1;
        o->c[m][0x4a] = 2;
        func_02016708(o->c[m], data_0211f8d8);
        e = func_0204688c(0x98, 0, 4);
        if (e != NULL) {
            func_02017768(e, (u16) m);
            *(u8 **) e           = data_021321e8;
            *(Obj **) (e + 0x90) = o;
            e[0x95]              = 0;
            *(u32 *) (e + 0x14) &= ~0xc00;
            *(u32 *) (e + 0x10) &= ~0xc00;
            *(u16 *) (e + 0x24) = 0xffff;
            *(u32 *) (e + 4) &= ~1;
            *(u32 *) (e + 0x14) = (*(u32 *) (e + 0x14) & ~0xf000) | 0x1000;
            func_02016708(e, data_0211f8e0);
            *(s32 *) (F + 0x2c) = 0x20000;
            *(s32 *) (F + 0x28) = 0;
            *(s32 *) (F + 0x24) = 0;
            *(s32 *) (F + 0x20) = -0x20000;
            func_02017380(e, *(W *) (F + 0x20), *(W *) (F + 0x24), *(W *) (F + 0x28), *(W *) (F + 0x2c));
        }
        o->d[m] = e;
    }
    o->head  = 0;
    o->count = 0;
    o->x300  = NULL;
    o->x7c   = 0;
    o->x31d  = 0;
    for (j = 0; j < 9; j++) {
        o->q[func_020f5cc0(o->head + o->count, 9)] = j;
        o->count++;
    }
    func_02051a50(3, 0, 0);
    func_0203cc08(1, 0);
    func_0203c3a4(3, 0x380000, 0x280000);
    o->x311 = *(s32 *) (o->xc + 0x6c) != 2;
    o->x31c = 0;
    o->x314 = 1;
    func_0206a448(o);
    p = o->x300;
    if (p == NULL || (r = *(u8 **) (*p + 0x130)) == NULL || *(s32 *) ((u8 *) p + 4) == 2) {
        func_02067698(o->xc, 0xffff, 0xffff);
    } else {
        r = ((VObj *) r)->vt[7](r);
        func_02067698(o->xc, *(u16 *) (r + 0xa), *(u16 *) (r + 0xc));
    }
}
