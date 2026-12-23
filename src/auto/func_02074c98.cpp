/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator*(s32 n) const {
        return Fx32(v * n);
    }
    Fx32 &Reduce(s32 lvl, s32 pct) {
        *this -= *this * Fx32((lvl * pct) << 12) / Fx32(0x64000);
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Actor {
    u8 pad[0xe0];
    u8 fe0[4];
};

struct G1 {
    u8 pad[0xf4];
    s32 ff4;
    Actor *q;
};

struct G2 {
    u8 pad[0xdac];
    s32 *fdac;
};

struct G3 {
    u32 flags;
    u8 pad4[0x5d - 4];
    u8 f5d;
};

struct Ent {
    s32 timer;
    s32 count;
    s32 state;
};

struct Obj {
    Fx32 v;
    Fx32 max;
    s32 f8;
    Fx32 rate;
    Ent e[5];
    s32 cd;
    s32 sel;
    Fx32 f54[5];
    Fx32 f68;
    s32 f6c;
    s32 f70;
    u8 f74;

    void Clamp() {
        if (v < Fx32(0)) {
            v = Fx32(0);
        }
        if (v > max) {
            v = max;
        }
    }
};

extern "C" {
extern G1 *data_0213e580;
extern G2 *data_02139fa4;
extern G3 *data_0213e434;
extern const Fx32 data_0213e568;
extern s32 data_0211fb40[];

void func_020379ac(void *);
void func_02018acc(void *);
s32 func_020187ec(void *);
s32 func_02064644(G3 *, s32);
void func_02074978(Obj *);
void func_020747f8(Obj *);
void func_020746f4(Obj *);
s32 func_01ffaf28(void *, s32, s32);
void func_01ffabc8(void *, s32, s32);
void func_02048108(G2 *, s32, s32, s32, s32, s32);
void func_020117e8(Actor *, s32, void *, s32);
}

struct Evt {
    s32 w[4];
    s32 f10;
    s32 f14;
    u8 f18;
};

extern "C" void func_02074c98(Obj *o) {
    s32 i;
    Ent *e;
    Actor *a;
    s32 busy;
    s32 act;
    if (o->f74 == 0) {
        return;
    }
    a = data_0213e580->q;
    if (a == 0) {
        return;
    }
    act = func_020187ec(a->fe0);
    // keep !(act == 0x32): with `act != 0x32` mwccarm 1.2 randomly merges it into the bit mask of the other values
    busy = (act != 7 && act != 17 && act != 18 && act != 19 && !(act == 0x32)) || (data_0213e434->flags & 0x80) ||
           (data_0213e434->flags & 0x40);
    if (act == 7 && !busy && func_02064644(data_0213e434, 0x36)) {
        func_02074978(o);
    }
    if (!func_02064644(data_0213e434, 0x13)) {
        if (o->v < Fx32(0x1000)) {
            o->v = Fx32(0x1000);
        }
    }
    func_020747f8(o);
    if (o->v <= Fx32(0)) {
        if (act == 7) {
            s32 n = data_02139fa4->fdac != 0 ? data_02139fa4->fdac[1] : 0x32;
            if (n == 12) {
                func_020746f4(o);
                return;
            }
        }
        if (act == 18 || act == 17 || act == 19 || func_01ffaf28(a->fe0, 0x32, 0)) {
            func_01ffabc8(a->fe0, 18, 0);
            func_01ffabc8(a->fe0, 17, 0);
            func_01ffabc8(a->fe0, 19, 0);
            func_01ffabc8(a->fe0, 0x32, 1);
            func_02048108(data_02139fa4, 12, 1, 0, 0, 0);
        } else {
            return;
        }
    }
    if (act == 7) {
        e = o->e;
        for (i = 0; i < 5; i++, e++) {
            if (e->state == 1 || e->state == 3) {
                Evt ev;
                func_020379ac(&ev);
                ev.f18 = 1;
                ev.f10 = data_0211fb40[i];
                func_020117e8(a, 0x33, &ev, 0);
                o->f54[i] = Fx32(0x1e0000);
                o->f68    = Fx32(0x1e0000);
                e->state++;
                func_02018acc(&ev);
                break;
            }
        }
    }
    o->v = o->v + o->rate;
    o->Clamp();
    o->rate = o->sel != -1 ? data_0213e568 : Fx32(0);
    if (o->v <= Fx32(0)) {
        o->rate = Fx32(0);
    }
    if (data_0213e580->ff4 == 9 && !func_01ffaf28(a->fe0, 0x12, 0)) {
        o->rate = Fx32(data_0213e568.v * 2).Reduce(data_0213e434->f5d, 5);
    }
    if (data_0213e580->ff4 == 10) {
        o->rate = Fx32(data_0213e568.v * 2).Reduce(data_0213e434->f5d, 5);
    }
    if (!func_02064644(data_0213e434, 0x13) && func_02064644(data_0213e434, 0x10)) {
        o->rate = Fx32(0x16c0);
    }
    if (busy) {
        o->rate = Fx32(0);
        if (o->v.v == 0) {
            o->v.v = 1;
        }
    }
}
