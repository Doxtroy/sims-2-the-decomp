/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f59a4(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Sub {
    virtual void f0();
};

struct Obj {
    u8 pad[0x24];
    Sub sub;
    u8 pad2[0x4c - 0x28];
    u8 f4c;
};

struct Q {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x214 - 8];
    u8 f214[4];
    u16 flag : 1;
    u16 mode : 4;
};

struct G1 {
    u8 pad[0xf8];
    Q *q;
};

struct G2 {
    u8 pad[8];
    s32 f8;
    u8 padc[0xdac - 0xc];
    s32 *fdac;
};

struct Pair {
    Fx32 a;
    Fx32 b;
    Fx32 Ratio() const {
        return a / b;
    }
};

struct G3 {
    u8 pad[0x216c];
    Pair s;
    u8 pad2[0x21b4 - 0x216c];
    s32 id;
};

static inline u16 GetMode(Q *q) {
    return q->flag == 1 ? q->mode : 5;
}

extern "C" {
extern u32 data_027e0004;
extern G1 *data_0213e0a8;
extern G2 *data_02139a84;
extern G3 *data_0213df5c;

void func_02087ec4(void *);
void func_020659f0(void *);
void func_02076204(Obj *, s32);
void func_02088350(void *);
void func_020884f0(void *, void *, s32, u16, s32);
void func_02072cf0(void *, Fx32, s32);
void func_02079e18(void *);
void func_0205e044(void *);

void func_02076cdc(Obj *o) {
    Q *q;
    s32 n;
    u16 m;

    if ((data_027e0004 & 8) == 8) {
        return;
    }
    func_02087ec4(data_0213e0a8);
    if (data_02139a84->f8 != 0) {
        return;
    }
    func_020659f0(data_0213df5c);
    func_02076204(o, 0);
    q = data_0213e0a8->q;
    if (o->f4c == 1) {
        if ((q->f4 & 0x800000) != 0x800000) {
            func_02088350(q->f214);
        } else if (data_0213df5c->id != -1 && data_0213df5c->s.a > Fx32(0)) {
            if (q->flag != 1) {
                func_020884f0(q->f214, q, 1, data_0213df5c->id, 0);
            }
        } else {
            if (GetMode(q) == 1) {
                func_02088350(q->f214);
            }
        }
        func_02072cf0(&o->sub, data_0213df5c->s.Ratio(), 0);
    }
    o->sub.f0();
    func_02079e18((u8 *) data_0213df5c + 0x21e4);
    if (data_02139a84->fdac != 0) {
        n = data_02139a84->fdac[1];
    } else {
        n = 50;
    }
    if (n == 12) {
        func_0205e044((u8 *) data_0213df5c + 0x3038);
    }
}
}
