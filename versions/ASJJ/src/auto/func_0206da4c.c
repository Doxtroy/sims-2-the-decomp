/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W32;
typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;
typedef struct {
    u8 pad0[4];
    u16 x4;
    u8 x6;
    u8 x7;
} Q;
typedef struct {
    s32 x;
    s32 y;
} Pos;
typedef struct {
    u8 pad0[0x24];
    u8 x24[0x4678 - 0x24];
    s32 x4670[3];
} Glob;

typedef struct {
    u32 lo : 10;
    u32 mode : 2;
    u32 pal : 4;
    u32 hi : 16;
} F14;

typedef struct {
    u8 pad0[0x18];
    u8 *x18[6];
    u8 *x30[2];
    u8 *x38;
    u8 *x3c;
    u8 pad40[0x70 - 0x40];
    s32 x70;
    s32 x74;
    s32 x78;
    u8 pad7c[0x9c - 0x7c];
    u8 *x9c[4];
    void *xac[4];
    char xbc[4][4];
    u8 xcc[4];
    U16One xd0;
    u16 pad;
    u8 *xd4[3];
    s32 xe0;
} Obj;

extern u8 data_02131e40[];
extern u8 data_02131e98[];
extern u8 data_02131ec8[];
extern u8 data_02131e6c[];
extern Q data_0211f44c;
extern Q data_0211f41c[];
extern Pos data_0213dff8[];
extern Pos data_0213dfb0[];
extern Pos data_0213dfd8[];
extern Pos data_0213dfc0[];
extern Glob *data_0213df5c;
extern char data_02131ebc[];

u8 *func_020468a0(s32, s32, s32);
void func_02017760(u8 *, s32);
void func_02047bac(u8 *);
void func_02016700(u8 *, Q *);
void func_0206e318(u8 *, s32);
u16 func_0206e310(u8 *);
void func_0206e2ec(void *, void *);
void func_0201534c(void *, s32);
void func_02017378(u8 *, W32, W32, W32, W32);
s32 func_0206e2dc(u8 *);
u8 *func_020170bc(u8 *, s32);
int func_02107d28(char *, const char *, ...);
void func_02051b54(s32, s32, s32);
void *func_02018570(void *);
void func_02018518(void *, s32, s32);
void func_0206c458(Obj *);
void func_0203d190(s32, U16One);
void func_0203e270(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_0203d0ac(s32);
s32 func_0206673c(s32);
void func_020165b4(u8 *, s32);
s32 func_020524a8(s32);
s32 func_0205134c(s32, s32, s32, s32, s32);

void func_0206da4c(Obj *o) {
    u8 F[0x6C];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 *p;
    s32 t;
    u8 *pb;
    u16 *ph;

    for (i = 0; i < 6; i++) {
        p = func_020468a0(0x9c, 0, 4);
        if (p != NULL) {
            func_02017760(p, (u16) i);
            *(u8 **) p           = data_02131e40;
            *(Obj **) (p + 0x90) = o;
            func_02047bac(p + 0x94);
            *(s32 *) (p + 0x14) = (*(s32 *) (p + 0x14) & ~0xF000) | ((((u16) i + 6) & 0xF) << 12);
            *(s32 *) (p + 0x14) = (*(s32 *) (p + 0x14) & ~0xC00) | 0x800;
            *(s32 *) (p + 0x10) &= ~0xC00;
            *(s32 *) (p + 0x10) &= ~0x2000;
            func_02016700(p, &data_0211f44c);
            func_0206e318(p, 0);
            func_0206e2ec(p + 0x50, &data_0213dff8[func_0206e310(p)]);
            func_0201534c(F + 0x78 - 0x48, 0x10);
            func_0201534c(F + 0x74 - 0x48, 0x10);
            func_0201534c(F + 0x70 - 0x48, -0x10);
            func_0201534c(F + 0x6C - 0x48, -0x10);
            func_02017378(p, *(W32 *) (F + 0x6C - 0x48), *(W32 *) (F + 0x70 - 0x48), *(W32 *) (F + 0x74 - 0x48),
                          *(W32 *) (F + 0x78 - 0x48));
        }
        o->x18[i] = p;
    }

    p = func_020468a0(0x98, 0, 4);
    if (p != NULL) {
        func_02017760(p, 0);
        *(u8 **) p           = data_02131e98;
        *(Obj **) (p + 0x90) = o;
        *(s32 *) (p + 0x14)  = (*(s32 *) (p + 0x14) & ~0xF000) | 0x1000;
        *(s32 *) (p + 0x14)  = (*(s32 *) (p + 0x14) & ~0xC00) | 0xC00;
        *(s32 *) (p + 0x10) &= ~0xC00;
        *(s32 *) (p + 0x10) &= ~0x2000;
        func_02016700(p, &data_0211f41c[func_0206e2dc(p)]);
        func_0206e318(p, 1);
        func_0206e2ec(p + 0x50, &data_0213dfb0[func_0206e310(p)]);
        func_0201534c(F + 0x88 - 0x48, 0x10);
        func_0201534c(F + 0x84 - 0x48, 0x10);
        func_0201534c(F + 0x80 - 0x48, -0x10);
        func_0201534c(F + 0x7C - 0x48, -0x10);
        func_02017378(p, *(W32 *) (F + 0x7C - 0x48), *(W32 *) (F + 0x80 - 0x48), *(W32 *) (F + 0x84 - 0x48),
                      *(W32 *) (F + 0x88 - 0x48));
        p[0x94] = 0;
    }
    o->x38 = p;

    p = func_020468a0(0x98, 0, 4);
    if (p != NULL) {
        func_02017760(p, 1);
        *(u8 **) p           = data_02131e98;
        *(Obj **) (p + 0x90) = o;
        *(s32 *) (p + 0x14)  = (*(s32 *) (p + 0x14) & ~0xF000) | 0x1000;
        *(s32 *) (p + 0x14)  = (*(s32 *) (p + 0x14) & ~0xC00) | 0xC00;
        *(s32 *) (p + 0x10) &= ~0xC00;
        *(s32 *) (p + 0x10) &= ~0x2000;
        func_02016700(p, &data_0211f41c[func_0206e2dc(p)]);
        func_0206e318(p, 1);
        func_0206e2ec(p + 0x50, &data_0213dfb0[func_0206e310(p)]);
        func_0201534c(F + 0x98 - 0x48, 0x10);
        func_0201534c(F + 0x94 - 0x48, 0x10);
        func_0201534c(F + 0x90 - 0x48, -0x10);
        func_0201534c(F + 0x8C - 0x48, -0x10);
        func_02017378(p, *(W32 *) (F + 0x8C - 0x48), *(W32 *) (F + 0x90 - 0x48), *(W32 *) (F + 0x94 - 0x48),
                      *(W32 *) (F + 0x98 - 0x48));
        p[0x94] = 0;
    }
    o->x3c = p;

    for (j = 0; j <= 1; j++) {
        p = func_020468a0(0x74, 0, 4);
        if (p != NULL) {
            p = func_020170bc(p, 0);
        }
        o->x30[j]                          = p;
        ((F14 *) (o->x30[j] + 0x14))->pal  = 5;
        ((F14 *) (o->x30[j] + 0x14))->mode = 1;
        *(s32 *) (o->x30[j] + 0x10) &= ~0xC00;
        *(s32 *) (o->x30[j] + 0x10) &= ~0x2000;
        *(s32 *) (o->x30[j] + 0x4) &= ~1;
        func_02016700(o->x30[j], &data_0211f41c[j]);
    }

    *(s32 *) (F + 0x4C - 0x48)  = 0xAA000;
    t                           = *(s32 *) (F + 0x4C - 0x48);
    *(s32 *) (F + 0x50 - 0x48)  = t;
    *(s32 *) (o->x30[1] + 0x54) = t;

    for (k = 0; k < 4; k++) {
        u8 *q;
        q = func_020468a0(0x94, 0, 4);
        if (q != NULL) {
            func_02017760(q, (u16) k);
            *(u8 **) q           = data_02131ec8;
            *(Obj **) (q + 0x90) = o;
            *(s32 *) (q + 0x4) &= ~1;
            t                          = data_0213dfd8[(u16) k].x;
            *(s32 *) (F + 0x64 - 0x48) = t;
            *(s32 *) (q + 0x50)        = t;
            t                          = data_0213dfd8[(u16) k].y;
            *(s32 *) (F + 0x68 - 0x48) = t;
            *(s32 *) (q + 0x54)        = t;
            *(s32 *) (F + 0x60 - 0x48) = 0x16000;
            *(s32 *) (F + 0x5C - 0x48) = 0xC000;
            *(s32 *) (F + 0x58 - 0x48) = -0xC000;
            *(s32 *) (F + 0x54 - 0x48) = -0xC000;
            func_02017378(q, *(W32 *) (F + 0x54 - 0x48), *(W32 *) (F + 0x58 - 0x48), *(W32 *) (F + 0x5C - 0x48),
                          *(W32 *) (F + 0x60 - 0x48));
        }
        o->x9c[k]                    = q;
        *(char **) (F + 0x48 - 0x48) = o->xbc[k];
        o->xcc[k]                    = data_0213df5c->x24[k];
        func_02107d28(o->xbc[k], data_02131ebc, o->xcc[k]);
        if (data_0213df5c->x24[k] >= 0xFA) {
            func_02051b54(0, 9, 0);
        } else {
            func_02051b54(0, 0, 0);
        }
        o->xac[k] = func_02018570(F + 0x48 - 0x48);
        func_02018518(o->xac[k], (s16) (data_0213dfd8[k].x >> 12), 0xB2);
        *(s32 *) ((u8 *) o->xac[k] + 0x14) = (*(s32 *) ((u8 *) o->xac[k] + 0x14) & ~0xC00) | 0x400;
    }

    func_02051b54(3, 0, 0);
    o->x70 = 0;
    o->x74 = -1;
    func_0206c458(o);
    func_0203d190(3, o->xd0);
    pb    = F + 0xB0 - 0x48;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (F + 0xAC - 0x48);
    ph[0] = 0;
    ph[1] = 0;
    func_0203e270(3, 0x1A60, 0, 0x10, 0x10, 0xF0, *(U16Pair *) (F + 0xAC - 0x48), *(U8Quad *) (F + 0xB0 - 0x48), 0);
    func_0203d0ac(3);

    for (m = 0; m < 3; m++) {
        p = func_020468a0(0x9c, 0, 4);
        if (p != NULL) {
            func_02017760(p, (u16) m);
            *(u8 **) p           = data_02131e6c;
            *(Obj **) (p + 0x90) = o;
            func_02047bac(p + 0x94);
            *(s32 *) (p + 0x14) = (*(s32 *) (p + 0x14) & ~0xF000) | ((((u16) m + 0xD) & 0xF) << 12);
            *(s32 *) (p + 0x14) = (*(s32 *) (p + 0x14) & ~0xC00) | 0x800;
            *(s32 *) (p + 0x10) &= ~0xC00;
            *(s32 *) (p + 0x10) &= ~0x2000;
            func_02016700(p, &data_0211f41c[(u16) m + 7]);
            func_0206e318(p, 1);
            func_020165b4(p, func_0206673c(data_0213df5c->x4670[(u16) m]));
            func_0206e2ec(p + 0x50, &data_0213dfc0[(u32) (u16) m]);
            func_0201534c(F + 0xA8 - 0x48, 0x10);
            func_0201534c(F + 0xA4 - 0x48, 0xC);
            func_0201534c(F + 0xA0 - 0x48, -0x10);
            func_0201534c(F + 0x9C - 0x48, -0xC);
            func_02017378(p, *(W32 *) (F + 0x9C - 0x48), *(W32 *) (F + 0xA0 - 0x48), *(W32 *) (F + 0xA4 - 0x48),
                          *(W32 *) (F + 0xA8 - 0x48));
        }
        o->xd4[m] = p;
    }
    o->xe0 = -1;
    func_02051b54(3, 0, 0);
    o->x78 = func_0205134c(1, 0x80, 0xB, func_020524a8(0x72C), 1);
    func_02051b54(0, 0, -1);
}
