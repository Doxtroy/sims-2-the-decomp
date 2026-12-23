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
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct MapInfo {
    u16 *tiles;
    u8 w;
    u8 h;
};

/* Created by func_020b3ee8; func_020b5cf0 moves the cursor, func_020b60d8 tests the shot against a tile map */
struct AimScreen {
    u8 *owner;
    s32 state;
    s32 unk_08;
    Fx32 x;
    Fx32 y;
    Fx32 speedX;
    Fx32 speedY;
    Fx32 shotX;
    Fx32 shotY;
    Fx32 targetX;
    s32 map;
    Fx32 mapX;
    Fx32 mapY;
    s32 frame;
    s32 frameEnd;
    s32 level;
    s32 unk_40;
    s32 unk_44;
    s32 score;
    s32 best;
    s32 shots;
    u8 hits[5];
};

extern "C" {
extern AimScreen *data_0213f920;
extern Fx32 data_0213f940[];
extern Fx32 data_0213f92c[];
extern MapInfo data_021260c0;
extern MapInfo data_02126138[];
extern s32 data_0212616c[];
s32 func_0204c928(s32 n);
s32 func_0204cbb4(s32 lo, s32 hi);
s32 func_020d5680(s32 sound, void *pos);
s32 func_020b60d8(void);
}

static inline s32 LevelIndex() {
    return data_0213f920->level - 1;
}

static inline void Reset() {
    data_0213f920->targetX = Fx32(0x34000);
    data_0213f920->x       = Fx32(0x34000);
    data_0213f920->y       = Fx32(0x10000);
    data_0213f920->score   = 0;
    data_0213f920->level   = 1;
    data_0213f920->state   = 0;
    data_0213f920->unk_08  = 0;
    data_0213f920->speedX  = Fx32(0);
    data_0213f920->speedY  = Fx32(0);
    data_0213f920->shots   = 0;
    data_0213f920->map     = -1;
}

/* Per-frame update: slide the target and the background map, end the round when the animation is over, and
   move the shot until it hits the target (state 2), misses beside it (4, 5) or falls short of it (3) */
extern "C" void func_020b55b0(void) {
    if (data_0213f920->state != 4 && data_0213f920->state != 5) {
        data_0213f920->targetX += data_0213f940[LevelIndex()];
        if (data_0213f920->targetX.Int() >= 0x80) {
            data_0213f920->targetX = Fx32((-data_021260c0.w * 8) << 12);
        }
    }

    if (data_0213f920->map < 0) {
        if (func_0204c928(10)) {
            data_0213f920->map  = func_0204cbb4(0, 2);
            data_0213f920->mapX = Fx32(0x80000);
            data_0213f920->mapY = Fx32(func_0204cbb4(0x10, 0x50) << 12);
        }
    } else {
        data_0213f920->mapX -= Fx32(0x400);
        if (data_02126138[data_0213f920->map].w * 8 + data_0213f920->mapX.Int() < 0) {
            data_0213f920->map = -1;
        }
    }

    if (data_0213f920->frame == data_0213f920->frameEnd) {
        if (data_0213f920->state == 4 || data_0213f920->state == 5) {
            Reset();
        } else if (data_0213f920->state == 2 || data_0213f920->state == 3) {
            if (data_0213f920->shots < 5) {
                func_020d5680(0x23, data_0213f920->owner + 0x78);
                data_0213f920->state = 0;
            } else {
                bool all = true;
                for (s32 i = 0; i < 5; i++) {
                    if (!data_0213f920->hits[i]) {
                        all = false;
                        break;
                    }
                }
                if (all) {
                    data_0213f920->level++;
                    if (data_0213f920->level > 10) {
                        data_0213f920->level = 10;
                    }
                    data_0213f920->shots = 0;
                    data_0213f920->state = 0;
                    func_020d5680(0x23, data_0213f920->owner + 0x78);
                } else {
                    Reset();
                }
            }
        }
    }

    if (data_0213f920->state == 0) {
        data_0213f920->shotX = data_0213f920->x + Fx32(0x12000);
        data_0213f920->shotY = data_0213f920->y + Fx32(0xb000);
    }
    if (data_0213f920->state != 1) {
        return;
    }

    s32 hit    = 0;
    Fx32 speed = data_0213f92c[data_0212616c[LevelIndex()]];
    if (func_020b60d8()) {
        s32 idx = data_0212616c[LevelIndex()] - 1;
        if (idx < 0) {
            idx = 0;
        }
        speed = data_0213f92c[idx];
    }
    if (data_0213f920->shotX >= data_0213f920->targetX + Fx32(-0x4000) &&
        data_0213f920->shotX < data_0213f920->targetX + Fx32(0xc000)) {
        hit = 1;
    } else if (data_0213f920->shotX >= data_0213f920->targetX + Fx32(0xc000) &&
               data_0213f920->shotX < data_0213f920->targetX + Fx32(0x12000)) {
        hit = 2;
    } else if (data_0213f920->shotX >= data_0213f920->targetX + Fx32(0x12000) &&
               data_0213f920->shotX < data_0213f920->targetX + Fx32(0x20000)) {
        hit = 3;
    }
    data_0213f920->shotY += speed;
    if (data_0213f920->shotY > Fx32(0x78000)) {
        data_0213f920->shotY = Fx32(0x78000);
    }

    if (hit != 0 && data_0213f920->shotY >= Fx32(0x6e000)) {
        switch (hit) {
            case 1:
                func_020d5680(0x21, data_0213f920->owner + 0x78);
                data_0213f920->state = 2;
                data_0213f920->score += data_0213f920->level * data_0213f920->unk_44;
                data_0213f920->hits[data_0213f920->shots++] = 1;
                data_0213f920->frame                        = 0;
                data_0213f920->frameEnd                     = 0x30;
                break;
            case 2:
                func_020d5680(0x1f, data_0213f920->owner + 0x78);
                data_0213f920->state                        = 4;
                data_0213f920->hits[data_0213f920->shots++] = 0;
                data_0213f920->frame                        = 0;
                data_0213f920->frameEnd                     = 0x30;
                break;
            case 3:
                func_020d5680(0x1f, data_0213f920->owner + 0x78);
                data_0213f920->state                        = 5;
                data_0213f920->hits[data_0213f920->shots++] = 0;
                data_0213f920->frame                        = 0;
                data_0213f920->frameEnd                     = 0x30;
                break;
        }
    } else if (data_0213f920->shotY == Fx32(0x78000)) {
        func_020d5680(0x1f, data_0213f920->owner + 0x78);
        data_0213f920->state                        = 3;
        data_0213f920->hits[data_0213f920->shots++] = 0;
        data_0213f920->frame                        = 0;
        data_0213f920->frameEnd                     = 0x30;
    }
    if (data_0213f920->score > data_0213f920->best) {
        data_0213f920->best = data_0213f920->score;
    }
}
