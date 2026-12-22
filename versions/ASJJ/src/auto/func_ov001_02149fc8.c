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
    u8 pressed;
} Btn;

typedef struct {
    u8 pad[0x24];
    Btn *up;
    Btn *down;
    Btn *btn[3];
    s32 f38;
    s32 first;
    s32 count;
    s32 f44;
    s32 f48;
    s32 items[1];
} Obj;

extern u8 data_ov001_0214ac14;
extern u32 data_ov001_0214acc0;
extern u8 *data_0213df5c;

void func_02051dbc(W16);
void func_02051b54(s32, s32, s32);
u8 *func_020524a8(s32);
void func_0205134c(s32, s32, s32, u8 *, s32);
void func_0203c878(s32, s32, s32, s32, s32);
void func_02050970(s32);
void func_02050a80(u8 *);
Item *func_02073f54(s32);
void func_020d54a8(s32);
void func_ov001_02149e3c(Obj *, s32);

void func_ov001_02149fc8(Obj *o) {
    s32 i;
    s32 money;
    u8 t;
    Btn *b;
    s32 i2;
    s32 n2;
    s32 max2;
    s32 x2;
    s32 y2;
    s32 idx2;
    Item *it2;
    s32 i1;
    s32 n1;
    s32 max1;
    s32 x1;
    s32 y1;
    s32 idx1;
    Item *it1;

    b          = o->up;
    t          = b->pressed;
    b->pressed = 0;
    if (t) {
        if (o->first == 0) {
            return;
        }
        o->first--;
        func_02051dbc(*(W16 *) &data_ov001_0214ac14);
        func_0203c878(0, 2, 7, 0x1c, 0xc);
        i1   = 0;
        max1 = *(s32 *) &data_ov001_0214acc0;
        n1   = o->count;
        if ((u32) n1 >= data_ov001_0214acc0) {
            n1 = max1;
        }
        for (; i1 < n1; ++i1) {
            x1    = i1 * 0x78 + 0x80;
            y1    = i1 * 0x23 + 0x39;
            money = *(s32 *) (data_0213df5c + 0x2f68);
            if (func_02073f54(o->items[o->first + i1])->price <= money) {
                func_02051b54(3, 0, -1);
            } else {
                func_02051b54(3, 3, -1);
            }
            idx1 = o->first + i1;
            it1  = func_02073f54(o->items[idx1]);
            func_02050a80(func_020524a8(o->items[idx1] + 0x43));
            func_0205134c(x1, 0x42, y1, func_020524a8(0x95c), 0);
            func_02050a80(func_020524a8(it1->b3 + 0x43));
            func_0205134c(x1 + 0x30, 0x42, y1 + 0xd, func_020524a8(0x95d), 0);
            func_02050970(it1->price);
            func_0205134c(x1 + 0x60, 0xd4, y1, func_020524a8(0x1c), 2);
        }
        func_020d54a8(0x161);
        return;
    }
    b          = o->down;
    t          = b->pressed;
    b->pressed = 0;
    if (t) {
        if ((u32) (o->first + 3) >= (u32) o->count) {
            return;
        }
        o->first++;
        func_02051dbc(*(W16 *) &data_ov001_0214ac14);
        func_0203c878(0, 2, 7, 0x1c, 0xc);
        i2   = 0;
        max2 = *(s32 *) &data_ov001_0214acc0;
        n2   = o->count;
        if ((u32) n2 >= data_ov001_0214acc0) {
            n2 = max2;
        }
        for (; i2 < n2; ++i2) {
            x2    = i2 * 0x78 + 0x80;
            y2    = i2 * 0x23 + 0x39;
            money = *(s32 *) (data_0213df5c + 0x2f68);
            if (func_02073f54(o->items[o->first + i2])->price <= money) {
                func_02051b54(3, 0, -1);
            } else {
                func_02051b54(3, 3, -1);
            }
            idx2 = o->first + i2;
            it2  = func_02073f54(o->items[idx2]);
            func_02050a80(func_020524a8(o->items[idx2] + 0x43));
            func_0205134c(x2, 0x42, y2, func_020524a8(0x95c), 0);
            func_02050a80(func_020524a8(it2->b3 + 0x43));
            func_0205134c(x2 + 0x30, 0x42, y2 + 0xd, func_020524a8(0x95d), 0);
            func_02050970(it2->price);
            func_0205134c(x2 + 0x60, 0xd4, y2, func_020524a8(0x1c), 2);
        }
        func_020d54a8(0x161);
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((u32) (o->first + i) < (u32) o->count) {
            b          = o->btn[i];
            t          = b->pressed;
            b->pressed = 0;
            if (t) {
                money = *(s32 *) (data_0213df5c + 0x2f68);
                if (func_02073f54(o->items[o->first + i])->price <= money) {
                    func_020d54a8(0x159);
                    func_ov001_02149e3c(o, o->first + i);
                    return;
                }
                func_020d54a8(0x171);
            }
        }
    }
}
