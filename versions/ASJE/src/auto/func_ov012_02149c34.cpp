/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Tm {
    s32 v;
    Tm() {}
    s32 Since(s32 base) const {
        return (s32) ((s64) v - base);
    }
};

struct Dt {
    s32 y, m, d, w;
};

struct Rec {
    u8 pad[0x1a];
    u8 b1a;
    u8 pad1b[0x2c - 0x1b];
};

struct Item {
    u8 id;
    u8 pad[3];
};

struct Grp {
    Item items[21];
    s32 n;
};

struct Game {
    u8 pad[0x68];
    s32 f68;
    u8 pad6c[0x21dc - 0x6c];
    Rec rec[1];
    u8 pad21dc[0x2f78 - 0x21dc - 0x2c];
    u8 st;
    u8 pad2f79[0x41f8 - 0x2f79];
    Grp grp[1];
    u8 pad4250[0x480c - 0x41f8 - 0x58];
    s32 now;
};

struct O {
    u8 pad[0x30];
    u16 kind;
    u16 idx;
};

extern "C" {
void func_0203cd5c(s32);
void func_020519d8(s32, s32, s32);
void *func_020521e0(s32);
s32 func_020512c0(s32, s32, s32, void *, s32);
s32 func_02077e7c(Rec *, s32);
Tm func_0208266c(Rec *);
Dt func_020d97e4(s32 *);
void func_0205095c(s32);
void func_02050948(s32);
void func_02050934(s32);
void func_02050a78(void *, s32);
void func_02050970(s32, s32);
s32 func_02073378(Grp *g);
Fx32 func_02077a34(s32 kind);
s32 func_02077c10(s32 kind);
s32 func_02073f14(s32 kind);
u8 *func_0208af58(s32 id);
extern Game *data_0213e2f4;

void func_ov012_02149c34(O *o) {
    s32 h;
    s32 diff;
    s32 base;
    s32 h2;
    Fx32 t;
    u16 bonus;
    u16 sum;
    u8 i;
    u16 k;
    u16 n;
    s32 r;

    func_0203cd5c(0);
    func_020519d8(3, 0, 0);
    h = func_020512c0(1, 0xf, 0xd, func_020521e0(o->kind + 0x43), 0);
    if (func_02077e7c(data_0213e2f4->rec, o->kind) != 0) {
        h = func_020512c0(h, 0xf, 0x25, func_020521e0(0x99e), 0);
    } else {
        Tm tm = func_0208266c(&data_0213e2f4->rec[o->idx]);
        Dt d  = func_020d97e4(&tm.v);
        base  = data_0213e2f4->now;
        diff  = func_0208266c(&data_0213e2f4->rec[o->idx]).Since(base);
        func_0205095c(d.m);
        func_02050948(d.d);
        func_02050934(diff / 86400 + 1);
        if ((s32) data_0213e2f4->st <= 3 && o->kind == 0x14) {
            h2 = func_020512c0(h, 0xf, 0x4d, func_020521e0(0x99d), 0);
        } else {
            h2 = func_020512c0(h, 0xf, 0x4d, func_020521e0(0x99c), 0);
        }
        func_02050a78(func_020521e0(o->idx + 0x143), 0);
        func_02050a78(func_020521e0(data_0213e2f4->rec[o->idx].b1a + 0x826), 1);
        h2 = func_020512c0(h2, 0xf, 0x25, func_020521e0(0x99a), 0);
        h  = func_020512c0(h2, 0xf, 0x39, func_020521e0(0x99b), 0);
    }
    h = func_020512c0(h, 0xf, 0x61, func_020521e0(0x99f), 0);
    h = func_020512c0(h, 0xf, 0x75, func_020521e0(0x9a0), 0);
    h = func_020512c0(h, 0xf, 0x89, func_020521e0(0x9a1), 0);
    h = func_020512c0(h, 0xf, 0x9d, func_020521e0(0x9a3), 0);
    func_02073378(data_0213e2f4->grp);
    bonus = func_02077c10(o->kind);
    t     = func_02077a34(o->kind);
    func_02050970(bonus, 0);
    h   = func_020512c0(h, 0x82, 0x61, func_020521e0(0x1c), 0);
    sum = 0;
    k   = func_02073f14(o->kind);
    for (i = 0; i < data_0213e2f4->grp[k].n; i++) {
        sum += *(s16 *) (func_0208af58(data_0213e2f4->grp[k].items[i].id) + 0xe);
    }
    n = (Fx32(sum << 12) * Fx32(20)).Int();
    func_02050970(n, 0);
    h = func_020512c0(h, 0x82, 0x75, func_020521e0(0x1c), 0);
    func_02050970(t.Int(), 0);
    h = func_020512c0(h, 0x82, 0x89, func_020521e0(0x1c), 0);
    r = bonus + t.Int() + n;
    if (data_0213e2f4->f68 == 0) {
        r = (Fx32(r << 12) * Fx32(0x10cc)).Int();
    }
    func_02050970(r, 0);
    func_020512c0(h, 0x82, 0x9d, func_020521e0(0x1c), 0);
}
}
