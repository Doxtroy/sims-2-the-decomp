/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} W16;

typedef struct {
    u16 price;
    u8 b2;
    u8 b3;
} Item;

typedef struct {
    u8 pad[0x8c];
    u8 f8c;
} Sub;

typedef struct {
    u8 pad[0x24];
    Sub *s24;
    Sub *s28;
    u8 pad2[0x3c - 0x2c];
    s32 first;
    s32 count;
    s32 sel;
    s32 f48;
    s32 items[1];
} Obj;

typedef struct {
    s32 money;
    s32 earned;
    s32 spent;
    u8 flag;
} Money;

extern u16 data_ov001_0214b0f8;
extern u32 data_ov001_0214b1a0;
extern u8 *data_0213e434;
extern u8 *data_02139fa4;

void func_020d59bc(s32);
void func_020734a0(u8 *, s32, s32);
void func_0206466c(u8 *, s32, s32);
void func_ov001_02149b8c(Obj *);
void func_02051b80(W16);
void func_02051a50(s32, s32, s32);
u8 *func_02052258(s32);
void func_02051338(s32, s32, s32, u8 *, s32);
void func_0203c844(s32, s32, s32, s32, s32);
void func_020509d4(s32);
void func_02050ab4(u8 *);
Item *func_02073f6c(s32);
void func_ov001_0214a980(Obj *);

void func_ov001_02149e3c(Obj *o) {
    Money *m;
    u8 f;
    s32 d;
    u8 *g;
    s32 item;
    s32 i;
    s32 n;
    s32 max;
    s32 x;
    s32 y;
    s32 money;
    s32 idx;
    Item *it;

    f           = o->s24->f8c;
    o->s24->f8c = 0;
    if (f != 0) {
        func_ov001_0214a980(o);
        return;
    }
    f           = o->s28->f8c;
    o->s28->f8c = 0;
    if (f == 0) {
        return;
    }
    func_020d59bc(0x15c);
    d = -func_02073f6c(o->items[o->sel])->price;
    g = data_0213e434;
    *(s32 *) (g + 0x2f60) += d;
    m = (Money *) (g + 0x2f60);
    if (*(s32 *) (g + 0x2f60) > 999999) {
        m->money = 999999;
    } else if (*(s32 *) (g + 0x2f60) < 0) {
        m->money = 0;
    }
    if (d > 0) {
        m->flag = 1;
        m->earned += d;
        if (m->earned > 999999 || m->earned < 0) {
            m->earned = 999999;
        }
    } else {
        m->spent -= d;
        if (m->spent > 999999 || m->spent < 0) {
            m->spent = 999999;
        }
    }
    item = o->items[o->sel];
    if (item == 4) {
        func_020734a0(data_0213e434 + 0x41f8, item, 1);
        func_0206466c(data_0213e434, 10, 1);
    } else {
        if (item == 7) {
            func_0206466c(data_0213e434, 0x1f, 1);
        } else if (item == 0x1a) {
            *(u32 *) data_0213e434 |= 0x200;
            *(u32 *) data_0213e434 |= 0x400;
            *(u32 *) data_0213e434 |= 0x800;
        } else if (item == 0x10) {
            *(u32 *) data_0213e434 |= 0x1000;
            *(u32 *) data_0213e434 |= 0x2000;
            *(u32 *) data_0213e434 |= 0x4000;
        }
        g                                                  = data_0213e434;
        *((s32 *) (g + 0x4000) + o->items[o->sel] + 0x106) = *(s32 *) (g + 0x4000 + 0x80c) + 0x7080 - g[0x5f] * 0x2d0;
        g                                                  = data_02139fa4;
        *(s32 *) (g + 0xe38)                               = 0xa44;
        *(s32 *) (g + 0xe3c)                               = -1;
        *(u8 *) (g + 0xe40)                                = 0;
    }
    func_ov001_02149b8c(o);
    while (o->first != 0 && (u32) (o->first + 3) > (u32) o->count) {
        o->first--;
    }
    func_02051b80(*(W16 *) &data_ov001_0214b0f8);
    func_0203c844(0, 2, 7, 0x1c, 0xc);
    i   = 0;
    n   = o->count;
    max = *(s32 *) &data_ov001_0214b1a0;
    if ((u32) n >= data_ov001_0214b1a0) {
        n = max;
    }
    for (; i < n; ++i) {
        x     = i * 0x78 + 0x80;
        y     = i * 0x23 + 0x39;
        money = *(s32 *) (data_0213e434 + 0x2f60);
        if (func_02073f6c(o->items[o->first + i])->price <= money) {
            func_02051a50(3, 0, -1);
        } else {
            func_02051a50(3, 3, -1);
        }
        idx = o->first + i;
        it  = func_02073f6c(o->items[idx]);
        func_02050ab4(func_02052258(o->items[idx] + 0x43));
        func_02051338(x, 0x42, y, func_02052258(0x95c), 0);
        func_02050ab4(func_02052258(it->b3 + 0x43));
        func_02051338(x + 0x30, 0x42, y + 0xd, func_02052258(0x95d), 0);
        func_020509d4(it->price);
        func_02051338(x + 0x60, 0xd4, y, func_02052258(0x1c), 2);
    }
    func_0203c844(0, 4, 4, 0x18, 2);
    func_020509d4(*(s32 *) (data_0213e434 + 0x2f60));
    func_02051338(0x40, 0x80, 0x24, func_02052258(0x95b), 1);
    func_ov001_0214a980(o);
}
