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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    s32 Int() const {
        return v >> 12;
    }
};

/* Created by func_020b3ee8; func_020b60d8 tests the shot against a tile map.
   Member names are guesses from how the fields are used */
struct AimScreen {
    u8 *owner;
    s32 shotActive;
    s32 unk_08;
    Fx32 x;
    Fx32 y;
    Fx32 speedX;
    Fx32 speedY;
    Fx32 shotX;
    Fx32 shotY;
    Fx32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
};

struct Pad {
    u16 unk_00;
    u16 held;
    u16 unk_04;
    u16 unk_06;
};

extern "C" {
extern AimScreen *data_0213f920;
extern Pad *data_02139e8c;
s32 func_020d5680(s32 sound, void *pos);
}

/* Move the cursor with the D-pad (it speeds up and slows down) and start a shot with the button */
extern "C" void func_020b5cf0(void) {
    if (data_02139e8c->held & 0x20) {
        data_0213f920->speedX -= Fx32(0x200);
        if (data_0213f920->speedX < Fx32(-0x2000)) {
            data_0213f920->speedX = Fx32(-0x2000);
        }
    } else if (data_02139e8c->held & 0x10) {
        data_0213f920->speedX += Fx32(0x200);
        if (data_0213f920->speedX > Fx32(0x2000)) {
            data_0213f920->speedX = Fx32(0x2000);
        }
    } else if (data_0213f920->speedX < Fx32(0)) {
        data_0213f920->speedX += Fx32(0x200);
    } else if (data_0213f920->speedX > Fx32(0)) {
        data_0213f920->speedX -= Fx32(0x200);
    }

    if (data_02139e8c->held & 0x40) {
        data_0213f920->speedY -= Fx32(0x200);
        if (data_0213f920->speedY < Fx32(-0x2000)) {
            data_0213f920->speedY = Fx32(-0x2000);
        }
    } else if (data_02139e8c->held & 0x80) {
        data_0213f920->speedY += Fx32(0x200);
        if (data_0213f920->speedY > Fx32(0x2000)) {
            data_0213f920->speedY = Fx32(0x2000);
        }
    } else if (data_0213f920->speedY < Fx32(0)) {
        data_0213f920->speedY += Fx32(0x200);
    } else if (data_0213f920->speedY > Fx32(0)) {
        data_0213f920->speedY -= Fx32(0x200);
    }

    data_0213f920->x += data_0213f920->speedX;
    data_0213f920->y += data_0213f920->speedY;
    if (data_0213f920->x > Fx32(0x60000)) {
        data_0213f920->x = Fx32(0x60000);
    }
    if (data_0213f920->x < Fx32(0)) {
        data_0213f920->x = Fx32(0);
    }
    if (data_0213f920->y > Fx32(0x60000)) {
        data_0213f920->y = Fx32(0x60000);
    }
    if (data_0213f920->y < Fx32(0x10000)) {
        data_0213f920->y = Fx32(0x10000);
    }
    data_0213f920->unk_40 = 0x55 - (data_0213f920->y.Int() - 0x10);

    if (!(data_02139e8c->unk_06 & 2)) {
        return;
    }
    if (data_0213f920->shotActive != 0) {
        return;
    }
    data_0213f920->unk_44     = data_0213f920->unk_40;
    data_0213f920->shotX      = data_0213f920->x + Fx32(0x12000);
    data_0213f920->shotY      = data_0213f920->y + Fx32(0xb000);
    data_0213f920->shotActive = 1;
    data_0213f920->unk_34     = 0;
    data_0213f920->unk_38     = 1;
    func_020d5680(0x20, data_0213f920->owner + 0x78);
}
