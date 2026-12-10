/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    u16 a, b, c;
    U16Pair p0;
    U8Quad q0;
    U16Pair p1;
    U8Quad q1;
    U16Pair p2;
    U8Quad q2;
} Fr;

typedef struct {
    u8 pad[0xc];
    s32 fc;
    s32 f10;
    u8 pad2[0x28 - 0x14];
    u8 mode;
} Obj;

extern u16 data_02131a40;
extern u16 data_02131a3c;
extern u16 data_02131a44;
extern s32 data_027e0000;
extern u8 *data_02139fa4;

extern void func_0203cc08(s32, s32);
extern void func_0203cdd4(s32);
extern void func_0203cec4(s32);
extern void func_0203cfb0(s32);
extern void func_0203d078(s32);
extern void func_0203d208(s32, U16One);
extern void func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void func_0205077c(s32, s32, s32, s32, s32);
extern s32 func_0205166c(s32, s32, s32, s32, s32, s32);
extern void func_02051338(s32, s32, s32, s32, s32);
extern void func_02051a50(s32, s32, s32);
extern void func_02051b80(U16One);
extern s32 func_02052258(s32);
extern void func_02058b3c(u8 *);
extern void func_0205871c(u8 *, s32, s32, s32, s32, s32);
extern void func_02054010(Obj *);

void func_02054564(Obj *o) {
    Fr f;
    u8 *pb;
    u16 *ph;
    s32 r;
    s32 t;
    u8 *g;

    f.a = data_02131a40;
    f.b = data_02131a3c;
    f.c = data_02131a44;
    func_0203cfb0(0);
    func_0203cec4(0x1000);
    func_0203d208(0, *(U16One *) &f.c);
    func_02051b80(*(U16One *) &f.c);
    func_0203cc08(0, 0);
    func_0205077c(0x20, 0x2e, 0x2e, 0x2e, 0);
    func_02051a50(3, 0, 0);
    switch (o->mode) {
        case 0:
            func_0203d208(1, *(U16One *) &f.b);
            pb    = (u8 *) &f.q0;
            pb[0] = 0;
            pb[1] = 0;
            pb[2] = 0;
            pb[3] = 0;
            ph    = (u16 *) &f.p0;
            ph[0] = 0;
            ph[1] = 0;
            func_0203e23c(1, 0x1044, 0, 0, 0, 0x100, f.p0, f.q0, 0);
            *(u16 *) (0x05000000 + (data_027e0000 << 10)) = 0;
            func_0205166c(1, 0x80, 0xac, 0xe0, func_02052258(0xa1c), 1);
            return;
        case 6:
            *(u16 *) (0x05000000 + (data_027e0000 << 10)) = 0;
            func_0203cdd4(1);
            return;
        case 3:
            *(u16 *) (0x05000000 + (data_027e0000 << 10)) = 0;
            r                                             = func_0205166c(1, 0x80, 0x38, 0xe0, func_02052258(0), 1);
            func_0205166c(r, 0x80, 0x88, 0xf0, func_02052258(2), 1);
            return;
        case 1:
            func_0203d208(1, *(U16One *) &f.b);
            pb    = (u8 *) &f.q1;
            pb[0] = 0;
            pb[1] = 0;
            pb[2] = 0;
            pb[3] = 0;
            ph    = (u16 *) &f.p1;
            ph[0] = 0;
            ph[1] = 0;
            func_0203e23c(1, 0x1390, 0, 0, 0, 0x100, f.p1, f.q1, 0);
            func_02051338(1, 0x80, 0xa0, func_02052258(4), 1);
            return;
        case 2:
            func_0203d208(1, *(U16One *) &f.a);
            pb    = (u8 *) &f.q2;
            pb[0] = 0;
            pb[1] = 0;
            pb[2] = 0;
            pb[3] = 0;
            ph    = (u16 *) &f.p2;
            ph[0] = 0;
            ph[1] = 0;
            func_0203e23c(1, 0x1a86, 0, 0, 0, 0x100, f.p2, f.q2, 0);
            func_02051338(1, 0x80, 0xa0, func_02052258(3), 1);
            return;
        case 4:
            if (o->f10 != 0) {
                t = 0;
            } else {
                t = 3;
            }
            func_0203d078(0);
            g                    = data_02139fa4;
            *(s32 *) (g + 0xd90) = 0;
            *(s32 *) (g + 0xd94) = 0;
            *(s32 *) (g + 0xd98) = 0x1f;
            *(s32 *) (g + 0xda0) = 0xf;
            *(s32 *) (g + 0xd9c) = 0;
            *(u8 *) (g + 0xda4)  = 1;
            *(u8 *) (g + 0xda5)  = 0;
            *(s32 *) (g + 0x8)   = 0;
            func_02058b3c(g);
            func_0205871c(data_02139fa4, o->fc, -1, t, 0, 1);
            return;
        case 5:
            func_02054010(o);
            break;
    }
}
