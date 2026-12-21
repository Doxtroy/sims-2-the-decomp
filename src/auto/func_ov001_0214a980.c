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

extern u8 data_ov001_0214b100;
extern u8 data_ov001_0214b0f8;
extern u32 data_ov001_0214b1a0;
extern u8 *data_0213e434;

void func_0203d208(s32, W16);
void func_02051b80(W16);
void func_02051a50(s32, s32, s32);
u8 *func_02052258(s32);
void func_02051338(s32, s32, s32, u8 *, s32);
void func_0203c844(s32, s32, s32, s32, s32);
void func_020509d4(s32);
void func_02050ab4(u8 *);
Item *func_02073f6c(s32);
void func_ov001_02149cb8(Obj *, s32);

void func_ov001_0214a980(Obj *o) {
    s32 i;
    s32 n;
    s32 max;
    s32 x;
    s32 y;
    s32 money;
    s32 idx;
    Item *it;
    o->f48 = 0;
    func_0203d208(2, *(W16 *) &data_ov001_0214b100);
    func_ov001_02149cb8(o, 0);
    func_02051b80(*(W16 *) &data_ov001_0214b0f8);
    func_0203c844(0, 2, 7, 0x1c, 0xc);
    i   = 0;
    max = *(s32 *) &data_ov001_0214b1a0;
    n   = o->count;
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
}
