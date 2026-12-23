/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Stamp {
    s32 t;
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
};

struct Slot {
    u8 pad[0x10];
    s32 state;
    u32 flags;
    u8 pad18[2];
    u8 type;
    u8 pad1b[5];
    Stamp when;
    void *thing;
    u8 pad28[4];
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct News {
    u16 text;
    s32 who;
    u8 day;
};

struct O {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
    u8 pada0c[0xd0c - 0xa0c];
    News news[8];
};

struct Game {
    u8 pad[0x2f78];
    u8 st;
    u8 pad2f79[0x4530 - 0x2f79];
    u8 o4530[1];
};

extern "C" {
extern Game *data_0213e2f4;
void func_0205f09c(void *, const Stamp *);
Date func_020d97e4(const Stamp *);
s32 func_0204c8b0(s32);
s32 func_0204cb3c(s32, s32);
void func_0207f9ec(O *o, s32 idx, s32 pay);

void func_02077f2c(O *o, const Stamp *last, const Stamp *now) {
    s32 diff;
    u8 n;
    u8 lo;
    u8 cnt;
    u8 pct;
    u8 hi;
    u8 i;
    u8 j;

    if (data_0213e2f4->st == 0) {
        return;
    }
    diff = now->t - last->t;
    func_0205f09c(data_0213e2f4->o4530, now);
    n   = 0;
    lo  = 0;
    cnt = 0;
    pct = 0;
    hi  = 6;
    if (diff < -3660) {
        o->news[0].text = 0x9ef;
        o->news[0].who  = 0;
        o->news[0].day  = 0;
        o->news[1].text = 0x9ef;
        o->news[1].who  = 1;
        o->news[1].day  = 0;
        n += 2;
    } else if (diff >= 31536000) {
        o->news[0].text = 0x9ee;
        o->news[0].who  = 0;
        o->news[0].day  = 0;
        n++;
        cnt = 3;
    } else if (diff >= 2592000) {
        o->news[0].text = 0x9ed;
        o->news[0].who  = 0;
        o->news[0].day  = 0;
        n++;
        cnt = 3;
        pct = 10;
    } else if (diff >= 604800) {
        o->news[0].text = 0x9ec;
        o->news[0].who  = 0;
        o->news[0].day  = 0;
        n++;
        cnt = 2;
        pct = 1;
    } else if (diff >= 86400) {
        o->news[0].text = 0x9eb;
        o->news[0].who  = 0;
        o->news[0].day  = 0;
        n++;
        cnt = 1;
        lo  = func_020d97e4(last).week;
        hi  = func_020d97e4(now).week;
    }
    for (i = 0; i < 5; i++) {
        if (o->e[i].slot != 0x3f && (o->slots[o->e[i].slot].when.t + 43200 < now->t || func_0204c8b0(pct) != 0)) {
            if (o->slots[o->e[i].slot].state == 5) {
                switch (o->slots[o->e[i].slot].type) {
                    case 1:
                        o->news[n].text = 0x9ea;
                        break;
                    case 2:
                        o->news[n].text = 0x9e9;
                        break;
                    case 3:
                        o->news[n].text = 0x9e8;
                        break;
                    case 4:
                        o->news[n].text = 0x9e6;
                        break;
                    case 0:
                    default:
                        o->news[n].text = 0x9e7;
                        break;
                }
                o->news[n].who = o->e[i].slot;
                o->news[n].day = func_020d97e4(&o->slots[o->e[i].slot].when).week;
                n++;
            }
            if (o->slots[o->e[i].slot].when.t < now->t) {
                func_0207f9ec(o, i, 1);
            } else {
                func_0207f9ec(o, i, 0);
            }
        }
    }
    for (j = 0; j < cnt; j++) {
        o->news[n].text = func_0204cb3c(0x9f1, 0xa0f);
        o->news[n].who  = func_0204cb3c(2, 0x16);
        if (o->news[n].who == 5 && (o->slots[5].flags & 1) == 0) {
            o->news[n].who = 0x14;
        }
        if (o->news[n].who == 0x2d) {
            o->news[n].who = 0x14;
        }
        if (lo < hi) {
            o->news[n].day = func_0204cb3c(lo, hi);
        } else if (func_0204c8b0(50) != 0) {
            o->news[n].day = func_0204cb3c(hi, 6);
        } else {
            o->news[n].day = func_0204cb3c(0, lo);
        }
        n++;
    }
}
}
