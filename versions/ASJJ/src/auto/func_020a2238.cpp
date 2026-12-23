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
    Fx32 &operator=(s32 x) {
        return *this = Fx32(x);
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

/* Launch minigame: states 0 and 1 pick the power and the angle with the gauge (func_020a2090),
   2 launches, 3 is the flight, 4 waits for a key to start again */
struct Launch {
    void *unk_00;
    Fx32 power;
    Fx32 angle; /* degrees */
    Fx32 x;
    Fx32 y;
    Fx32 speedX;
    Fx32 speedY;
    u8 unk_1C;
    Fx32 scroll;
    Fx32 gauge;
    u8 state;
    u8 gaugeUp;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
};

struct Pad {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
};

extern "C" {
extern Launch *data_0213e20c;
extern Pad *data_0213996c;
extern s16 data_0212ae60[];
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212ae60[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212ae60[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

/* Launch, flight and restart steps of the minigame */
extern "C" void func_020a2238(void) {
    if (data_0213e20c->state == 2) {
        /* 0x47: degrees to radians */
        Fx32 speed            = data_0213e20c->power * Fx32(0x800);
        data_0213e20c->speedX = speed * Cos(data_0213e20c->angle * Fx32(0x47));
        data_0213e20c->speedY = -speed * Sin(data_0213e20c->angle * Fx32(0x47));
        data_0213e20c->state++;
    } else if (data_0213e20c->state == 3) {
        data_0213e20c->x += data_0213e20c->speedX;
        data_0213e20c->y += data_0213e20c->speedY;
        if (data_0213e20c->x - data_0213e20c->scroll > Fx32(0x60000)) {
            data_0213e20c->scroll = data_0213e20c->x - Fx32(0x60000);
        }
        if (data_0213e20c->y < Fx32(0x74000)) {
            data_0213e20c->speedY += Fx32(0x199);
        } else {
            data_0213e20c->speedX = Fx32(0);
            data_0213e20c->speedY = Fx32(0);
            data_0213e20c->state  = 4;
        }
    } else if (data_0213e20c->state == 4) {
        if (data_0213996c->unk_06 & 2) {
            data_0213e20c->power   = 0;
            data_0213e20c->angle   = 0;
            data_0213e20c->unk_2C  = 0x40;
            data_0213e20c->unk_30  = 0x64;
            data_0213e20c->unk_34  = 0x40;
            data_0213e20c->unk_38  = 0x80;
            data_0213e20c->unk_3C  = 0x64;
            data_0213e20c->unk_40  = 0x80;
            data_0213e20c->x       = 0xa000;
            data_0213e20c->y       = 0x64000;
            data_0213e20c->speedX  = 0;
            data_0213e20c->speedY  = 0;
            data_0213e20c->unk_1C  = 0;
            data_0213e20c->scroll  = 0;
            data_0213e20c->state   = 0;
            data_0213e20c->gaugeUp = 1;
            data_0213e20c->gauge   = 0;
        }
    }
}
