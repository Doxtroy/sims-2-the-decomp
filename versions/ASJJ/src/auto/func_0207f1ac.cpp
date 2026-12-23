/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Vec3 {
    s32 x, y, z;
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
};

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

extern "C" {
extern s32 data_021283b8[];
s32 func_020f57ac(s32, s32);
}

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_021283b8[(u32) (month - 1)];
    if ((year & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return day + adj;
}

struct Stamp {
    s32 t;
    void Set(const Date *date) {
        t = (DateToDays(date->year + 2000, date->month, date->day) - 1) * 86400 + 0x80000000;
    }
    void Trunc() {
        if (t < 0) {
            t -= func_020f57ac(t + 0x80000000, 86400);
        } else {
            t -= func_020f57ac(t, 86400);
        }
    }
    void Add(s32 d) {
        t += d;
    }
};

struct Thing {
    u8 pad[0xa];
    u16 id;
    u8 padc[0x128 - 0xc];
    u8 f128[8];
};

struct Slot {
    u8 pad[8];
    s32 f8;
    s32 fc;
    s32 state;
    u8 pad14[0xc];
    Stamp time;
    Thing *thing;
    u8 pad28[4];
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
};

struct Game {
    u8 pad[0x12];
    u8 f12;
    u8 pad13[0x8c - 0x13];
    s32 f84;
    u8 pad88[0x2f60 - 0x88];
    Money money;
    u8 pad2f70[0x41f8 - 0x2f70];
    u8 f41f8[0x47f0 - 0x41f8];
    Date date;
};

struct Spot {
    u8 pad[0x19];
    u8 dir;
    u8 f1a;
};

extern "C" {
extern Game *data_0213df5c;
extern s32 data_0213e0a8;
extern u8 data_0211fd18[];
extern s32 data_027e0000;
s32 func_0204cbc0(s32, s32);
s32 func_0209b190(s32, s32);
Spot *func_0209b1f0(s32, s32, u8);
void func_0209afa0(Spot *, Vec3 *);
s32 func_0207354c(void *, s32);
void func_02018af0(void *, s32, Vec3 *, s32);

static inline void Swap(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

void func_0207f1ac(O *o, s32 idx, s32 kind) {
    u8 i;

    if (o->slots[idx].state != 1) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (idx == o->e[i].slot) {
            u8 n;
            Thing *t;
            o->e[i].kind = kind;
            o->slots[idx].time.Set(&data_0213df5c->date);
            o->slots[idx].time.Trunc();
            o->slots[idx].time.Add(0x7080);
            n = func_0204cbc0(1, 3);
            o->slots[idx].time.Add(n * 86400);
            o->e[i].cnt         = n;
            o->slots[idx].state = 5;
            data_0213df5c->f84++;
            Swap();
            if (data_0213df5c->f12 == 3) {
                data_0213df5c->money.Add(50);
            }
            t = o->slots[o->e[i].slot].thing;
            if (t != 0) {
                Vec3 v;
                s32 cnt = func_0209b190(data_0213e0a8, 0x12);
                v.x     = -0x1000;
                v.y     = 0;
                v.z     = 0x2d000;
                if (cnt > 0) {
                    Spot *s;
                    u8 last = cnt - 1;
                    do {
                        s = func_0209b1f0(data_0213e0a8, 0x12, func_0204cbc0(0, last));
                        func_0209afa0(s, &v);
                    } while (func_0207354c(data_0213df5c->f41f8, s->dir) == 0 || data_0211fd18[s->dir] == 0);
                    o->slots[t->id].f8 = s->dir;
                    o->slots[t->id].fc = s->f1a;
                }
                func_02018af0(t->f128, 0x1f, &v, 2);
            }
            Swap();
            return;
        }
    }
}
}
