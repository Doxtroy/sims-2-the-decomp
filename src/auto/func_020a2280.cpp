/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct St {
    u8 pad0[4];
    Fx32 f4;
    Fx32 f8;
    u8 padc[0x24 - 0xc];
    Fx32 f24;
    u8 f28;
    u8 f29;
};

struct Pad {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
};

extern "C" {
extern St *data_0213e6e4;
extern Pad *data_02139e8c;

void func_020a2280(void) {
    if (data_0213e6e4->f28 >= 2) {
        return;
    }
    if (data_0213e6e4->f29 != 0) {
        data_0213e6e4->f24 += Fx32(0x800);
        if (data_0213e6e4->f24 >= Fx32(0x20000)) {
            data_0213e6e4->f29 = 0;
        }
    } else {
        data_0213e6e4->f24 -= Fx32(0x800);
        if (data_0213e6e4->f24 <= Fx32(0)) {
            data_0213e6e4->f29 = 1;
        }
    }
    if ((data_02139e8c->f6 & 2) == 0) {
        return;
    }
    if (data_0213e6e4->f28 == 0) {
        data_0213e6e4->f28++;
        data_0213e6e4->f4  = data_0213e6e4->f24;
        data_0213e6e4->f24 = Fx32(0);
        data_0213e6e4->f29 = 1;
        return;
    }
    data_0213e6e4->f28++;
    data_0213e6e4->f8  = data_0213e6e4->f24 * Fx32(0x5a00) * Fx32(0x800);
    data_0213e6e4->f24 = Fx32(0);
    data_0213e6e4->f29 = 1;
}
}
