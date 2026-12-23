/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 total;
    s32 in;
    s32 out;
    u8 flag;
} Money;

typedef struct {
    u8 id;
    u8 pad1[3];
} Item;

typedef struct {
    Item items[21];
    s32 count;
} Room;

typedef struct {
    u8 pad0[0x26];
    u8 f26;
    u8 f27;
    u8 pad28[0x88 - 0x28];
    u8 state;
    s8 f89;
    s8 f8a;
    u8 f8b;
    u8 pad8c[2];
    u8 f8e;
    u8 f8f;
    u8 f90;
    u8 pad91[0x861 - 0x91];
    u8 redraw;
    u16 f862;
    u16 f864;
    u8 f866;
    u8 pad867;
    s32 f868;
    u8 f86c;
    u8 f86d;
    u8 f86e;
    u8 pad86f;
    s32 f870;
} Obj;

extern u8 *data_0213e2f4;
extern s32 data_0213e2f0;
extern u8 data_02131ddc[];
extern u8 data_02131de0[];

u16 func_0205f224(void *);
u16 func_020742f0(void *);
void func_020519d8(s32, s32, s32);
s32 func_020512c0(s32, s32, s32, u8 *, s32);
u8 *func_020521e0(s32);
void func_02108100(u8 *, u8 *, ...);
void func_02050a78(u8 *, s32);
s32 func_020645cc(u8 *, s32);

static inline void AddMoney(Money *m, s32 n) {
    m->total += n;
    if (m->total > 999999) {
        m->total = 999999;
    } else if (m->total < 0) {
        m->total = 0;
    }
    if (n > 0) {
        m->flag = 1;
        m->in += n;
        if (m->in > 999999 || m->in < 0) {
            m->in = 999999;
        }
    } else {
        m->out -= n;
        if (m->out > 999999 || m->out < 0) {
            m->out = 999999;
        }
    }
}

void func_0205b5c0(Obj *o, s32 *y, u8 *buf) {
    s32 total;
    s32 i;
    s32 j;
    Room *room;
    u8 num[36];

    total = func_0205f224(data_0213e2f4 + 0x4530) * 10;
    total += func_020742f0(data_0213e2f4 + 0x45e4) * 10;
    room = (Room *) (data_0213e2f4 + 0x41f8);
    for (i = 0; i < 6; i++, room++) {
        for (j = 0; j < room->count; j++) {
            switch (room->items[j].id) {
                case 0x6b:
                case 0x6d:
                case 0x6f:
                case 0x71:
                case 0x73:
                case 0x75:
                case 0x77:
                case 0x79:
                case 0x7b:
                case 0x7d:
                case 0x7f:
                case 0xba:
                case 0xbc:
                case 0xbe:
                case 0xc0:
                case 0xc2:
                case 0xc4:
                case 0xc6:
                case 0xc8:
                case 0xca:
                case 0xcc:
                case 0xce:
                case 0xd0:
                case 0xd2:
                case 0xd4:
                case 0xd6:
                case 0xd8:
                case 0xda:
                case 0xdc:
                case 0xde:
                case 0xe0:
                case 0xe2:
                case 0xe4:
                case 0xe6:
                case 0xe8:
                    total += 25;
                    break;
                case 6:
                case 9:
                    total += 10;
                    break;
                case 7:
                case 10:
                    total += 25;
                    break;
                case 8:
                case 11:
                    total += 50;
                    break;
            }
        }
    }
    if (**(u32 *volatile *) &data_0213e2f4 & 0x100) {
        total = 0;
    }
    if (total != data_0213e2f0) {
        data_0213e2f0 = total;
        o->redraw     = 1;
    }
    if (o->redraw != 0) {
        if (o->f89 == 0) {
            func_020519d8(6, 0, -1);
        } else {
            func_020519d8(5, 0, -1);
        }
        func_02108100(buf, data_02131ddc, func_020521e0(0x81c));
        *y = func_020512c0(*y, 0x80, (0 - o->f8a) * 0x14 + 0x2e, buf, 1);
        if (o->f89 == 1) {
            func_020519d8(6, 0, -1);
        } else {
            func_020519d8(5, 0, -1);
        }
        func_02108100(num, data_02131de0, data_0213e2f0);
        func_02050a78(num, 0);
        func_02108100(buf, data_02131ddc, func_020521e0(0x81d));
        *y = func_020512c0(*y, 0x80, (1 - o->f8a) * 0x14 + 0x2e, buf, 1);
        if (o->f89 == 2) {
            func_020519d8(6, 0, -1);
        } else {
            func_020519d8(5, 0, -1);
        }
        func_02108100(buf, data_02131ddc, func_020521e0(0x81e));
        *y = func_020512c0(*y, 0x80, (2 - o->f8a) * 0x14 + 0x2e, buf, 1);
        if (o->f89 == 3) {
            func_020519d8(6, 0, -1);
        } else {
            func_020519d8(5, 0, -1);
        }
        func_02108100(buf, data_02131ddc, func_020521e0(0x816));
        *y = func_020512c0(*y, 0x80, (3 - o->f8a) * 0x14 + 0x2e, buf, 1);
        if (o->f89 > 0) {
            o->f26 = 1;
        } else {
            o->f26 = 0;
        }
        if (o->f89 < 3) {
            o->f27 = 1;
        } else {
            o->f27 = 0;
        }
    }
    if (o->f90 != 0) {
        if (o->f89 == 3) {
            o->state = 0;
        } else if (o->f89 == 1) {
            o->state = 6;
            if (func_020645cc(data_0213e2f4, 7) == 0) {
                o->f862 = 0x822;
            } else if (data_0213e2f0 == 0) {
                o->f862 = 0x821;
            } else if (((Money *) (data_0213e2f4 + 0x2f60))->total >= data_0213e2f0) {
                AddMoney((Money *) (data_0213e2f4 + 0x2f60), -data_0213e2f0);
                *(u32 *) data_0213e2f4 |= 0x100;
                o->f862 = 0x81f;
            } else {
                o->f862 = 0x820;
            }
        } else {
            o->state = 7;
            o->f86c  = 0;
            o->f86d  = 0;
            o->f86e  = 0;
            o->f870  = 0x3f;
            if (o->f89 == 0) {
                o->f866 = 0;
            } else {
                o->f866 = 1;
            }
        }
    }
    if (o->f8e != 0) {
        o->f89++;
        if (o->f89 >= 4) {
            o->f89 = 3;
        }
        if (o->f89 > o->f8a + 3) {
            o->f8a++;
        }
        return;
    }
    if (o->f8f == 0) {
        return;
    }
    o->f89--;
    if (o->f89 >= 4 || o->f89 < 0) {
        o->f89 = 0;
    }
    if (o->f89 < o->f8a) {
        o->f8a--;
    }
}
