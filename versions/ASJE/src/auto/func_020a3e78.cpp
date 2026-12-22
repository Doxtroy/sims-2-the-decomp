/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5d7c(s32, s32);
void func_02083d50(void *, s32);
u8 *func_0208af58(s32);
void func_020820e0(s32, s32, s32);
void func_020645f4(u8 *, s32, s32);
extern u8 *data_0213e2f4;
extern s32 data_02125084[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5d7c(v, b.v));
    }
};

struct Pos {
    Fx32 x, y, z;
};

struct Item {
    s32 a, b;
    u8 type;
    u8 pad[3];
};

struct Board {
    s32 count;
    Item items[150];
    u8 grid[24][32];
};

struct Stats {
    u8 pad0[0xc];
    u8 a;
    u8 pad1[2];
    u8 b;
    u8 pad2[0x68 - 0x10];
    s32 money;
    u8 pad3[0x2144 - 0x6c];
    s32 n;
};

extern "C" s32 func_020a3e78(Board *o, Pos p) {
    s32 row = (p.y / Fx32(0x1b333)).v >> 12;
    s32 col = (p.x / Fx32(0x1b333)).v >> 12;
    u8 idx;
    u8 type;
    s32 ret;
    Stats *s;
    u8 *cell;
    s32 id;

    if (row < 0 || row >= 24 || col < 0 || col >= 32) {
        return 0;
    }
    cell = &o->grid[row][col];
    idx  = *cell;
    if (idx == 0xff) {
        return 0;
    }
    type = o->items[idx].type;
    s    = (Stats *) (data_0213e2f4 + 0x18);
    ret  = 0;
    switch (type) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
            if (s->n < 6) {
                id  = data_02125084[type];
                ret = 1;
                func_02083d50(s, id);
                s->money += *(s16 *) (func_0208af58(id) + 0xe);
                if (type == 6) {
                    func_020820e0((s32) (data_0213e2f4 + 0x21dc), 0x859, -1);
                }
            }
            break;
        case 1:
            if (s->a < 250) {
                s->a++;
                ret = 1;
                s->money += 40;
            }
            break;
        case 5:
            if (s->b < 250) {
                s->b++;
                ret = 1;
                s->money += 150;
            }
            break;
        case 8:
            if (s->n < 6) {
                ret = 1;
                func_02083d50(s, data_02125084[type]);
                func_020645f4(data_0213e2f4, 0x21, 0);
                func_020645f4(data_0213e2f4, 0x22, ret);
            }
            break;
    }
    if (ret != 0) {
        *cell = 0xff;
        o->count--;
    }
    return ret;
}
