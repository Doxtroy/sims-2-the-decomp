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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Pad {
    u16 x0;
    u16 held;
};

struct Cursor {
    s32 x0;
    s32 x4;
    Fx32 x;
    Fx32 y;
    Fx32 velX;
    Fx32 velY;
};

extern "C" {
extern Pad *data_0213996c;
extern Cursor *data_0213e200;
}

extern "C" void func_020a1a34(void) {
    if (data_0213996c->held & 0x20) {
        data_0213e200->velX -= Fx32(0x200);
        if (data_0213e200->velX < Fx32(-0x2000)) {
            data_0213e200->velX = Fx32(-0x2000);
        }
    } else if (data_0213996c->held & 0x10) {
        data_0213e200->velX += Fx32(0x200);
        if (data_0213e200->velX > Fx32(0x2000)) {
            data_0213e200->velX = Fx32(0x2000);
        }
    } else if (data_0213e200->velX < Fx32(0)) {
        data_0213e200->velX += Fx32(0x200);
    } else if (data_0213e200->velX > Fx32(0)) {
        data_0213e200->velX -= Fx32(0x200);
    }

    if (data_0213996c->held & 0x40) {
        data_0213e200->velY -= Fx32(0x200);
        if (data_0213e200->velY < Fx32(-0x2000)) {
            data_0213e200->velY = Fx32(-0x2000);
        }
    } else if (data_0213996c->held & 0x80) {
        data_0213e200->velY += Fx32(0x200);
        if (data_0213e200->velY > Fx32(0x2000)) {
            data_0213e200->velY = Fx32(0x2000);
        }
    } else if (data_0213e200->velY < Fx32(0)) {
        data_0213e200->velY += Fx32(0x200);
    } else if (data_0213e200->velY > Fx32(0)) {
        data_0213e200->velY -= Fx32(0x200);
    }

    data_0213e200->x += data_0213e200->velX;
    data_0213e200->y += data_0213e200->velY;
    if (data_0213e200->x > Fx32(0x58000)) {
        data_0213e200->x = Fx32(0x58000);
    }
    if (data_0213e200->x < Fx32(0x8000)) {
        data_0213e200->x = Fx32(0x8000);
    }
    if (data_0213e200->y > Fx32(0x68000)) {
        data_0213e200->y = Fx32(0x68000);
    }
    if (data_0213e200->y < Fx32(0x10000)) {
        data_0213e200->y = Fx32(0x10000);
    }
}
