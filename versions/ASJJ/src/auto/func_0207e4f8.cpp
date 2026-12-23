/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Ent {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u16 f18;
    u8 p1a[0xa];
    s32 f24;
    s32 f28;
};

struct Visit {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    Ent e[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Visit v[5];
};

struct Clock {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
    u32 hour;
};

struct Mgr {
    u8 pad[0xf0];
    u8 on;
    u8 padf1[3];
    s32 cur;
};

struct Sched {
    s8 from;
    s8 to;
    u8 pad2[2];
    s32 home;
    u8 pad8[0xc];
};

extern "C" {
extern u8 *data_0213df5c;
extern Sched data_021323f8[];
extern Mgr *data_0213e0a8;
extern u8 data_0211fd18[];
extern s32 data_0211fcc4[];
s32 func_0204c934(s32);
s32 func_0204cbc0(s32, s32);
s32 func_0207354c(u8 *, s32);

static inline u32 Hour(const Clock *c) {
    return c->hour;
}

void func_0207e4f8(O *o, s32 idx) {
    u8 k;

    if (o->e[idx].f8 == 0x21) {
        if (func_0204c934(1)) {
            if (o->e[idx].f10 == 5) {
                if (func_0204c934(25) || (Hour((Clock *) ((s32) data_0213df5c + 0x47f8)) >= data_021323f8[idx].from &&
                                          Hour((Clock *) ((s32) data_0213df5c + 0x47f8)) <= data_021323f8[idx].to)) {
                    for (k = 0; k < 5; k++) {
                        if (idx == o->v[k].slot) {
                            o->e[idx].f4 = o->v[k].kind;
                            break;
                        }
                    }
                } else {
                    s32 dest     = func_0204cbc0(0, 32);
                    o->e[idx].f4 = dest;
                    if (func_0204c934(15)) {
                        s32 home = data_021323f8[idx].home;
                        if (func_0207354c(data_0213df5c + 0x4200, home)) {
                            o->e[idx].f4 = home;
                        }
                    } else if (func_0204c934(2)) {
                        if (data_0213e0a8->on && func_0207354c(data_0213df5c + 0x4200, data_0213e0a8->cur) &&
                            data_0211fd18[data_0213e0a8->cur]) {
                            o->e[idx].f4 = data_0213e0a8->cur;
                        }
                    } else if (func_0204c934(25)) {
                        o->e[idx].f4 = data_0211fcc4[func_0204cbc0(0, 5)];
                    }
                    while (func_0207354c(data_0213df5c + 0x4200, o->e[idx].f4) == 0 || data_0211fd18[o->e[idx].f4] == 0) {
                        o->e[idx].f4 = func_0204cbc0(0, 32);
                    }
                }
            } else if (o->e[idx].f10 == 3) {
                s32 dest     = func_0204cbc0(0, 32);
                o->e[idx].f4 = dest;
                if (func_0204c934(15)) {
                    s32 home = data_021323f8[idx].home;
                    if (func_0207354c(data_0213df5c + 0x4200, home)) {
                        o->e[idx].f4 = home;
                    }
                } else if (func_0204c934(30)) {
                    if (data_0213e0a8->on && func_0207354c(data_0213df5c + 0x4200, data_0213e0a8->cur) &&
                        data_0211fd18[data_0213e0a8->cur]) {
                        o->e[idx].f4 = data_0213e0a8->cur;
                    }
                }
                while (func_0207354c(data_0213df5c + 0x4200, o->e[idx].f4) == 0 || data_0211fd18[o->e[idx].f4] == 0) {
                    o->e[idx].f4 = func_0204cbc0(0, 32);
                }
            } else if (o->e[idx].f10 == 10) {
                s32 n  = func_0204cbc0(0, 5);
                Ent *e = (Ent *) o + (u32) idx;
                e->f4  = data_0211fcc4[n];
                if (func_0207354c(data_0213df5c + 0x4200, o->e[(u32) idx].f4) == 0) {
                    do {
                        o->e[idx].f4 = data_0211fcc4[func_0204cbc0(0, 5)];
                    } while (func_0207354c(data_0213df5c + 0x4200, o->e[idx].f4) == 0);
                }
            }
        }
    } else {
        o->e[idx].f4 = o->e[idx].f8;
        o->e[idx].f8 = 0x21;
    }
    if (idx == 13) {
        Ent *e = &o->e[idx];
        if (e->f4 == 13) {
            e->f4 = 7;
        }
    }
}
}
