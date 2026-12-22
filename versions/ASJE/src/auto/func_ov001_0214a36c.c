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

extern u8 data_ov001_0214afb8;
extern u32 data_ov001_0214b060;
extern u8 *data_0213e2f4;

void func_02051b08(W16);
void func_020519d8(s32, s32, s32);
u8 *func_020521e0(s32);
void func_020512c0(s32, s32, s32, u8 *, s32);
void func_0203c7cc(s32, s32, s32, s32, s32);
void func_0205095c(s32);
void func_02050a3c(u8 *);
Item *func_02073ef4(s32);
void func_020d5880(s32);
void func_ov001_0214a1e0(Obj *, s32);

void func_ov001_0214a36c(Obj *o) {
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
        func_02051b08(*(W16 *) &data_ov001_0214afb8);
        func_0203c7cc(0, 2, 7, 0x1c, 0xc);
        i1   = 0;
        max1 = *(s32 *) &data_ov001_0214b060;
        n1   = o->count;
        if ((u32) n1 >= data_ov001_0214b060) {
            n1 = max1;
        }
        for (; i1 < n1; ++i1) {
            x1    = i1 * 0x78 + 0x80;
            y1    = i1 * 0x23 + 0x39;
            money = *(s32 *) (data_0213e2f4 + 0x2f60);
            if (func_02073ef4(o->items[o->first + i1])->price <= money) {
                func_020519d8(3, 0, -1);
            } else {
                func_020519d8(3, 3, -1);
            }
            idx1 = o->first + i1;
            it1  = func_02073ef4(o->items[idx1]);
            func_02050a3c(func_020521e0(o->items[idx1] + 0x43));
            func_020512c0(x1, 0x42, y1, func_020521e0(0x95c), 0);
            func_02050a3c(func_020521e0(it1->b3 + 0x43));
            func_020512c0(x1 + 0x30, 0x42, y1 + 0xd, func_020521e0(0x95d), 0);
            func_0205095c(it1->price);
            func_020512c0(x1 + 0x60, 0xd4, y1, func_020521e0(0x1c), 2);
        }
        func_020d5880(0x161);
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
        func_02051b08(*(W16 *) &data_ov001_0214afb8);
        func_0203c7cc(0, 2, 7, 0x1c, 0xc);
        i2   = 0;
        max2 = *(s32 *) &data_ov001_0214b060;
        n2   = o->count;
        if ((u32) n2 >= data_ov001_0214b060) {
            n2 = max2;
        }
        for (; i2 < n2; ++i2) {
            x2    = i2 * 0x78 + 0x80;
            y2    = i2 * 0x23 + 0x39;
            money = *(s32 *) (data_0213e2f4 + 0x2f60);
            if (func_02073ef4(o->items[o->first + i2])->price <= money) {
                func_020519d8(3, 0, -1);
            } else {
                func_020519d8(3, 3, -1);
            }
            idx2 = o->first + i2;
            it2  = func_02073ef4(o->items[idx2]);
            func_02050a3c(func_020521e0(o->items[idx2] + 0x43));
            func_020512c0(x2, 0x42, y2, func_020521e0(0x95c), 0);
            func_02050a3c(func_020521e0(it2->b3 + 0x43));
            func_020512c0(x2 + 0x30, 0x42, y2 + 0xd, func_020521e0(0x95d), 0);
            func_0205095c(it2->price);
            func_020512c0(x2 + 0x60, 0xd4, y2, func_020521e0(0x1c), 2);
        }
        func_020d5880(0x161);
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((u32) (o->first + i) < (u32) o->count) {
            b          = o->btn[i];
            t          = b->pressed;
            b->pressed = 0;
            if (t) {
                money = *(s32 *) (data_0213e2f4 + 0x2f60);
                if (func_02073ef4(o->items[o->first + i])->price <= money) {
                    func_020d5880(0x159);
                    func_ov001_0214a1e0(o, o->first + i);
                    return;
                }
                func_020d5880(0x171);
            }
        }
    }
}
