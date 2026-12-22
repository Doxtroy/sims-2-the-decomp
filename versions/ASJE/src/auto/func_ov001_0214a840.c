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

extern u8 data_ov001_0214afc0;
extern u8 data_ov001_0214afb8;
extern u32 data_ov001_0214b060;
extern u8 *data_0213e2f4;

void func_0203d190(s32, W16);
void func_02051b08(W16);
void func_020519d8(s32, s32, s32);
u8 *func_020521e0(s32);
void func_020512c0(s32, s32, s32, u8 *, s32);
void func_0203c7cc(s32, s32, s32, s32, s32);
void func_0205095c(s32);
void func_02050a3c(u8 *);
Item *func_02073ef4(s32);
void func_ov001_02149b78(Obj *, s32);

void func_ov001_0214a840(Obj *o) {
    s32 i;
    s32 n;
    s32 max;
    s32 x;
    s32 y;
    s32 money;
    s32 idx;
    Item *it;
    o->f48 = 0;
    func_0203d190(2, *(W16 *) &data_ov001_0214afc0);
    func_ov001_02149b78(o, 0);
    func_02051b08(*(W16 *) &data_ov001_0214afb8);
    func_0203c7cc(0, 2, 7, 0x1c, 0xc);
    i   = 0;
    max = *(s32 *) &data_ov001_0214b060;
    n   = o->count;
    if ((u32) n >= data_ov001_0214b060) {
        n = max;
    }
    for (; i < n; ++i) {
        x     = i * 0x78 + 0x80;
        y     = i * 0x23 + 0x39;
        money = *(s32 *) (data_0213e2f4 + 0x2f60);
        if (func_02073ef4(o->items[o->first + i])->price <= money) {
            func_020519d8(3, 0, -1);
        } else {
            func_020519d8(3, 3, -1);
        }
        idx = o->first + i;
        it  = func_02073ef4(o->items[idx]);
        func_02050a3c(func_020521e0(o->items[idx] + 0x43));
        func_020512c0(x, 0x42, y, func_020521e0(0x95c), 0);
        func_02050a3c(func_020521e0(it->b3 + 0x43));
        func_020512c0(x + 0x30, 0x42, y + 0xd, func_020521e0(0x95d), 0);
        func_0205095c(it->price);
        func_020512c0(x + 0x60, 0xd4, y, func_020521e0(0x1c), 2);
    }
}
