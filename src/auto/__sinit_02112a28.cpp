/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);

/* 20.12 fixed point */
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

static inline Fx32 Div(s32 a, Fx32 b) {
    return Fx32(func_020f5eb8(a, b.v));
}

struct Obj {
    u8 unk0[0x10];
    Fx32 x, y, z;
    Fx32 angle;
    u8 unk20[0x10];
    u8 unk30;
};

extern "C" {
extern Obj data_0213a278;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112a28(void) {
    data_0213a278.x.v   = 0x60000;
    data_0213a278.y.v   = 0x60000;
    data_0213a278.z.v   = 0x60000;
    data_0213a278.unk30 = 0;
    data_0213a278.angle = Div(0x3243, Fx32(0x4000)); /* pi / 4 */
}
}
