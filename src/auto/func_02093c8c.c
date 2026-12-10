/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 d[0x300];
} PalD;
typedef struct {
    PalD d;
    u8 f300;
    u8 f301;
} Pal;

typedef struct {
    u8 p0[4];
    u8 *f4;
    s32 f8;
    s32 fc;
    u8 keys[0x14];
    Pal *f24;
} Obj;

extern u8 *data_0213e434;
extern u8 *data_02139fa4;
extern u8 *data_0213e580;
extern s32 data_027e0000;
extern Pal data_0213e710[];

s32 func_02083d1c(u8 *, u32);
void func_02083d60(void *, s32);
void func_02083dc8(void *, s32);
s32 func_0205871c(u8 *a, u32 b, u32 c, u32 d, u32 e, u32 f);
void func_02073b48(u8 *, s32, s32);
void func_02018af8(void *, s32, void *, s32);

s32 func_02093c8c(Obj *o) {
    u8 *w;
    u8 *base;
    s32 r;
    s32 j;
    s32 found;
    s32 i;
    u8 *p;
    Pal *dst;
    s32 k;
    s32 x;
    u8 *t;
    s32 v;
    u8 *q = (u8 *) o;

    w = data_0213e434 + 0x18;
    r = func_02083d1c(w, 0x16);
    if (r != 6) {
        func_02083d60(w, r);
    }
    if (*(s32 *) (w + 0x2144) >= 6) {
        func_0205871c(data_02139fa4, 0x98b, 0x98a, 0, 0, 1);
        return 0;
    }
    found = 0;
    base  = data_0213e434 + 0x41f8;
    for (i = 0; i < 6; i++) {
        p = base + i * 0x58;
        for (j = 0; j < *(s32 *) (p + 0x54); j++) {
            if (p[j * 4] == 0x16) {
                func_02073b48(base, i, j);
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
    }
    {
        Pal *src  = o->f24;
        dst       = &data_0213e710[5];
        dst->d    = src->d;
        dst->f300 = src->f300;
        dst->f301 = src->f301;
    }
    dst->f300 |= 1;
    dst->f300 |= 2;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_02018af8(o->f4 + 0x128, 8, *(void **) (data_0213e580 + 0xf8), 2);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    o->f8 = 0;
    o->fc = 0;
    k     = o->f8;
    x     = o->fc;
    while (k > x) {
        t = q + (k - 1);
        v = t[0x10];
        t = q + k;
        k -= 1;
        t[0x10] = v;
        x       = o->fc;
    }
    t       = q + x;
    t[0x10] = 0x25;
    o->fc++;
    o->f8++;
    func_02083dc8(w, 0x16);
    return 4;
}
