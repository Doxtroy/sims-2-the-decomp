/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct St {
    u8 pad0[0x24];
    Fx32 x24;
    u8 n;
};

struct Glyph {
    u16 rows[8];
};

extern "C" {
extern St *data_0213e5a4;
extern Glyph data_02124e18[];
extern Glyph data_02124f18;
void func_020a1fa0(s32, s32, Glyph *, u8);

void func_020a203c(void) {
    if (data_0213e5a4->n >= 2) {
        return;
    }
    if (!(data_0213e5a4->x24 > Fx32(0x10000))) {
        func_020a1fa0(0x28, 0x28, &data_02124e18[(u8) data_0213e5a4->x24.Int()], data_0213e5a4->n + 1);
        func_020a1fa0(0x28, 0x30, &data_02124e18[(u8) data_0213e5a4->x24.Int()], data_0213e5a4->n + 1);
    } else {
        func_020a1fa0(0x28, 0x28, &data_02124f18, data_0213e5a4->n + 1);
        func_020a1fa0(0x38, 0x28, &data_02124e18[(u8) (data_0213e5a4->x24 - Fx32(0x10000)).Int()], data_0213e5a4->n + 1);
        func_020a1fa0(0x28, 0x30, &data_02124f18, data_0213e5a4->n + 1);
        func_020a1fa0(0x38, 0x30, &data_02124e18[(u8) (data_0213e5a4->x24 - Fx32(0x10000)).Int()], data_0213e5a4->n + 1);
    }
}
}
