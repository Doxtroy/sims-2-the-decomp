/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colors256 : 1;
    u16 screenBase : 5;
    u16 wrap : 1;
    u16 size : 2;
} U16One;
typedef struct {
    u16 type : 2;
    u16 kind : 3;
    u16 comp : 2;
    u16 pad : 5;
    u16 n : 4;
} Hdr;
typedef struct {
    u16 lo, hi;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

extern s32 data_027e0000;
Hdr *func_02044538(void *);
void func_0203f1b8(void *, s32, s32);
void func_020462cc(void *dst, void *src, u32 size);
U16Pair func_0203dc44(void *a, u32 b, s32 c, s32 d, U8Quad e, U16Pair f, s32 g, s32 h, u8 i);
s32 func_0203b9c4(s32);
void func_020fcf7c(void *, void *);
void func_020fcdcc(void *, void *);
void func_01ff8000(void *, void *, void *);

U16Pair func_0203de9c(U16One a0, void *a1, s32 a2, void *a3, s32 a4, s32 a5, s32 a6, U16Pair a7, U8Quad a8, s32 flags) {
    volatile U16Pair res;
    volatile U16Pair t1c;
    volatile U16Pair t20;
    volatile U16Pair t24;
    volatile U16Pair t28;
    volatile U16Pair t2c;
    volatile U16Pair t30;
    volatile U16Pair t34;
    volatile U16Pair zero;
    s32 b;
    Hdr *hdr;
    U16Pair *z;
    u16 *data;
    u8 *p;
    s32 off;
    s32 c;
    s32 n;
    s32 sh;
    s32 mode;
    s32 comp;
    s32 dst;
    u16 sz;

    hdr   = func_02044538(a1);
    z     = (U16Pair *) &zero;
    z->lo = 0;
    z->hi = 0;
    res   = zero;
    data  = (u16 *) hdr + 1;
    off   = (hdr->n) * ((flags & 0x40) ? 0x100 : 0x10);
    if (a6 <= 0) {
        a6 = 0x100;
    }
    switch (hdr->type) {
        case 0:
            c = 0;
            break;
        case 1:
            c = 0x200;
            break;
        case 2:
            c = 0x20;
            break;
        default:
            c = 0;
            break;
    }
    if (c == 0) {
        flags |= 1;
    }
    a5 += off;
    a4 += off;
    if ((flags & 1) == 0) {
        n = c / 2 - a5;
        if (n >= a6) {
            n = a6;
        }
        if (n > 0 && (u8) (flags & 0x40) == 0) {
            func_0203f1b8(data + a5, a4, n);
        }
    }
    p = (u8 *) data + c;
    switch (hdr->kind) {
        case 1:
            if ((flags & 8) == 0) {
                t2c.lo = ((u16 *) p)[2];
                t2c.hi = ((u16 *) p)[3];
                func_020462cc((void *) ((data_027e0000 << 21) + 0x6000000), p + 8, (((u16 *) p)[0] << 16) | ((u16 *) p)[1]);
                t1c = t2c;
                res = t1c;
            }
            break;
        case 2:
            flags |= 4;
        case 6:
            if ((flags & 2) == 0) {
                b = (flags & 0x200) != 0;
                if (flags & 0x100) {
                    if (flags & 0x40) {
                        sh = a4 / 256;
                    } else {
                        sh = a4 / 16;
                    }
                } else {
                    sh = 0;
                }
                if (flags & 0x80) {
                    mode = 2;
                } else if (flags & 0x10) {
                    mode = 1;
                } else {
                    mode = 0;
                }
                t20 = func_0203dc44(p, a0.screenBase, a0.size, mode, a8, a7, a2, sh, b);
                res = t20;
            } else {
                {
                    u16 x, y;
                    t30.lo = ((u16 *) p)[0];
                    x      = t30.lo;
                    t30.hi = ((u16 *) p)[1];
                    y      = t30.hi;
                    t24.lo = x;
                    x      = t24.lo;
                    t24.hi = y;
                    y      = t24.hi;
                    res.lo = x;
                    res.hi = y;
                }
            }
            {
                u16 x, y;
                t34.lo = ((u16 *) p)[0];
                x      = t34.lo;
                t34.hi = ((u16 *) p)[1];
                y      = t34.hi;
                t28.lo = x;
                x      = t28.lo;
                t28.hi = y;
                y      = t28.hi;
                n      = x * y;
            }
            if ((u8) (flags & 0x10) == 0) {
                n <<= 1;
            }
            p += ((n + 3) & ~3) + 4;
        case 4:
            if ((flags & 4) == 0) {
                comp = hdr->comp;
                dst  = func_0203b9c4(a0.charBase);
                if ((u8) (flags & 0x20)) {
                    dst += a2 << 6;
                } else {
                    dst += a2 << 5;
                }
                sz = *(u16 *) p;
                switch (comp) {
                    case 0:
                        func_020462cc((void *) dst, p + 2, sz);
                        break;
                    case 1:
                        func_020fcf7c(p + 2, (void *) dst);
                        break;
                    case 2:
                        func_020fcdcc(p + 2, (void *) dst);
                        break;
                    case 3:
                        func_01ff8000(p + 2, (void *) dst, 0);
                        break;
                }
            }
            break;
    }
    return res;
}
