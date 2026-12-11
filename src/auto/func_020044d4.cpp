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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Obj {
    u8 pad[0x50];
    Vec2 pos;
    u8 pad58[0x60 - 0x58];
    Fx32 a;
    Fx32 b;
    u8 pad68[4];
    Fx32 c;
};

struct Game {
    u8 pad[0x2e8];
    s32 busy;
    u8 pad2ec[2];
    u8 state;
    u8 pad2ef[0x34c - 0x2ef];
    Obj *obj;
};

extern "C" {
extern Game *data_02139250;
void func_020168a4(void *, s32);

void func_020044d4(void) {
    Game *g = data_02139250;
    if (g->busy > 0) {
        return;
    }
    if (g->obj == NULL) {
        return;
    }
    if (g->obj->pos.x < Fx32(0x8f000)) {
        return;
    }
    g->obj->a = Fx32(0x2000);
    g->obj->b = Fx32(-0x6000);
    g->obj->c = Fx32(0x333);
    g->state  = 3;
    func_020168a4(g->obj, 2);
}
}
