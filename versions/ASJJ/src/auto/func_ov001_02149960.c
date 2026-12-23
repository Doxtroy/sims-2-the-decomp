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

extern u16 data_ov001_0214ac14;
extern u32 data_ov001_0214acc0;
extern u8 *data_0213df5c;
extern u8 *data_02139a84;

void func_020d54a8(s32);
void func_02073490(u8 *, s32, s32);
void func_02064720(u8 *, s32, s32);
void func_ov001_021496ac(Obj *);
void func_02051dbc(W16);
void func_02051b54(s32, s32, s32);
u8 *func_020524a8(s32);
void func_0205134c(s32, s32, s32, u8 *, s32);
void func_0203c878(s32, s32, s32, s32, s32);
void func_02050970(s32);
void func_02050a80(u8 *);
Item *func_02073f54(s32);
void func_ov001_0214a49c(Obj *);

void func_ov001_02149960(Obj *o) {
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
        func_ov001_0214a49c(o);
        return;
    }
    f           = o->s28->f8c;
    o->s28->f8c = 0;
    if (f == 0) {
        return;
    }
    func_020d54a8(0x15c);
    d = -func_02073f54(o->items[o->sel])->price;
    g = data_0213df5c;
    *(s32 *) (g + 0x2f68) += d;
    m = (Money *) (g + 0x2f68);
    if (*(s32 *) (g + 0x2f68) > 999999) {
        m->money = 999999;
    } else if (*(s32 *) (g + 0x2f68) < 0) {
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
        func_02073490(data_0213df5c + 0x4200, item, 1);
        func_02064720(data_0213df5c, 10, 1);
    } else {
        if (item == 7) {
            func_02064720(data_0213df5c, 0x1f, 1);
        } else if (item == 0x1a) {
            *(u32 *) data_0213df5c |= 0x200;
            *(u32 *) data_0213df5c |= 0x400;
            *(u32 *) data_0213df5c |= 0x800;
        } else if (item == 0x10) {
            *(u32 *) data_0213df5c |= 0x1000;
            *(u32 *) data_0213df5c |= 0x2000;
            *(u32 *) data_0213df5c |= 0x4000;
        }
        g                                                  = data_0213df5c;
        *((s32 *) (g + 0x4008) + o->items[o->sel] + 0x106) = *(s32 *) (g + 0x4008 + 0x80c) + 0x7080 - g[0x67] * 0x2d0;
        g                                                  = data_02139a84;
        *(s32 *) (g + 0xe38)                               = 0xa44;
        *(s32 *) (g + 0xe3c)                               = -1;
        *(u8 *) (g + 0xe40)                                = 0;
    }
    func_ov001_021496ac(o);
    while (o->first != 0 && (u32) (o->first + 3) > (u32) o->count) {
        o->first--;
    }
    func_02051dbc(*(W16 *) &data_ov001_0214ac14);
    func_0203c878(0, 2, 7, 0x1c, 0xc);
    i   = 0;
    n   = o->count;
    max = *(s32 *) &data_ov001_0214acc0;
    if ((u32) n >= data_ov001_0214acc0) {
        n = max;
    }
    for (; i < n; ++i) {
        x     = i * 0x78 + 0x80;
        y     = i * 0x23 + 0x39;
        money = *(s32 *) (data_0213df5c + 0x2f68);
        if (func_02073f54(o->items[o->first + i])->price <= money) {
            func_02051b54(3, 0, -1);
        } else {
            func_02051b54(3, 3, -1);
        }
        idx = o->first + i;
        it  = func_02073f54(o->items[idx]);
        func_02050a80(func_020524a8(o->items[idx] + 0x43));
        func_0205134c(x, 0x42, y, func_020524a8(0x95c), 0);
        func_02050a80(func_020524a8(it->b3 + 0x43));
        func_0205134c(x + 0x30, 0x42, y + 0xd, func_020524a8(0x95d), 0);
        func_02050970(it->price);
        func_0205134c(x + 0x60, 0xd4, y, func_020524a8(0x1c), 2);
    }
    func_0203c878(0, 4, 4, 0x18, 2);
    func_02050970(*(s32 *) (data_0213df5c + 0x2f68));
    func_0205134c(0x40, 0x80, 0x24, func_020524a8(0x95b), 1);
    func_ov001_0214a49c(o);
}
