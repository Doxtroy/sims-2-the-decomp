/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct {
    u16 flags;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u16 fa;
    u16 *fc;
    u16 *f10;
    u16 f14;
    u16 pad16;
} Fade;

typedef struct {
    u16 *p;
    u16 *q;
    u16 *r;
    u16 *s;
} T10;

extern s32 data_027e0000;
extern s32 data_021397f0[];
extern T10 data_02139810[];
extern T10 data_02139818[];

void func_020444f8(u16);
void func_02046384(void *, s32, s32);

void func_0203e648(Fade *e) {
    s32 go;
    u16 *dst;
    u16 *src;
    u32 n;
    u16 s;
    u16 d;
    u8 steps;
    u16 dr;
    u16 dg;
    u16 db;
    u16 r;
    u16 g;
    u16 b;
    u16 flags;

    if (e->flags & 0x20) {
        if (e->f4-- == 0) {
            e->f4 = e->f5;
            go    = 1;
        } else {
            go = 0;
        }
    } else {
        go = 1;
    }
    if (e->f3 == 0) {
        if (e->flags & 0x10) {
            e->f9++;
            if (e->f9 >= e->f8) {
                e->f9 = 0;
            }
            e->f3  = e->f2;
            e->f10 = e->fc + e->f9 * 16;
            return;
        }
        e->flags &= ~1;
        if (e->f14 != 0xffff) {
            func_020444f8(e->f14);
            e->f14 = 0xffff;
        }
        func_02046384(e, 0, 0x18);
        e->f14 = 0xffff;
        if (data_021397f0[data_027e0000] != 0) {
            data_021397f0[data_027e0000]--;
        }
        return;
    }
    if (go == 0) {
        return;
    }
    flags = e->flags;
    if (flags & 4) {
        dst = data_02139818[data_027e0000].p;
    } else {
        dst = data_02139810[data_027e0000].p;
    }
    dst += e->f6;
    if (flags & 8) {
        src = e->f10 + (e->f6 & 0xf);
    } else {
        src = e->f10 + e->f6;
    }
    for (n = e->fa; n != 0; n--) {
        s = *src;
        d = *dst;
        if (d != s) {
            steps = e->f3;
            dr    = d & 0x1f;
            r     = ((s & 0x1f) - dr) / steps + dr;
            dg    = (d & 0x3e0) >> 5;
            g     = (((s & 0x3e0) >> 5) - dg) / steps + dg;
            db    = (d & 0x7c00) >> 10;
            b     = (((s & 0x7c00) >> 10) - db) / steps + db;
            *dst  = (r & 0x1f) | ((g << 5) & 0x3e0) | ((b << 10) & 0x7c00);
        }
        dst++;
        src++;
    }
    e->flags |= 2;
    e->f3--;
}
