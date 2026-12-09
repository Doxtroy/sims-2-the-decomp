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
};

struct Obj {
    u8 pad0[0x10];
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    s32 f14;
    Fx32 f18;
    Fx32 f1c;
    Fx32 f20;
    Fx32 f24;
    Fx32 f28;
    Fx32 f2c;
};

extern "C" {

static inline s32 ReadS32(u8 **p) {
    s32 v = *(s32 *) *p;
    *p += 4;
    return v;
}

static inline u16 ReadU16(u8 **p) {
    u16 v = *(u16 *) *p;
    *p += 2;
    return v;
}

static inline Fx32 DegToRad(Fx32 a) {
    return Fx32((s32) (((s64) a.v * 0x47 + 0x800) >> 12));
}

s32 func_02044e1c(Obj *o, u8 **p) {
    o->f24 = DegToRad(Fx32(ReadS32(p)));
    o->f28 = DegToRad(Fx32(ReadS32(p)));
    o->f2c = DegToRad(Fx32(ReadS32(p)));
    o->f1c = Fx32(ReadS32(p) >> 1);
    o->f20 = Fx32(ReadS32(p) >> 1);
    o->f18 = Fx32(ReadS32(p) >> 1);
    o->f10 = ReadU16(p);
    o->f11 = ReadU16(p);
    o->f12 = ReadS32(p);
    o->f14 = ReadS32(p) >> 12;
    return 1;
}
}
