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
    u8 pad[0x3c];
    s32 first;
    s32 count;
    s32 f44;
    s32 f48;
    s32 items[1];
} Obj;

extern u8 data_ov001_0214ac1c;
extern u8 data_ov001_0214ac14;
extern u32 data_ov001_0214acc0;
extern u8 *data_0213df5c;

void func_0203d23c(s32, W16);
void func_02051dbc(W16);
void func_02051b54(s32, s32, s32);
u8 *func_020524a8(s32);
void func_0205134c(s32, s32, s32, u8 *, s32);
void func_0203c878(s32, s32, s32, s32, s32);
void func_02050970(s32);
void func_02050a80(u8 *);
Item *func_02073f54(s32);
void func_ov001_021497dc(Obj *, s32);

void func_ov001_0214a49c(Obj *o) {
    s32 i;
    s32 n;
    s32 max;
    s32 x;
    s32 y;
    s32 money;
    s32 idx;
    Item *it;
    o->f48 = 0;
    func_0203d23c(2, *(W16 *) &data_ov001_0214ac1c);
    func_ov001_021497dc(o, 0);
    func_02051dbc(*(W16 *) &data_ov001_0214ac14);
    func_0203c878(0, 2, 7, 0x1c, 0xc);
    i   = 0;
    max = *(s32 *) &data_ov001_0214acc0;
    n   = o->count;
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
}
