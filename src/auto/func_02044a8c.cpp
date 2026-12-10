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
static inline u32 ReadU32(u32 **s) {
    u32 *p = *s;
    u32 v  = *p++;
    *s     = p;
    return v;
}

struct Base {
    virtual void Load(u32 **s);
};

struct Elem : Base {
    Fx32 x, y, z;
};

struct E24 : Elem {
    u8 pad[0x24 - 0x10];
};
struct E30 : Elem {
    u8 pad[0x30 - 0x10];
};

struct Owner {
    void *arr;
    u8 count;
    u8 type;
};

extern "C" void *func_02046880(s32 a, s32 b, s32 c);
extern "C" void *func_02112110(void *a, s32 b, s32 c, s32 d, void *e, void *f);
extern "C" void func_0204499c(void);
extern "C" void func_020448f8(void);
extern "C" void func_02044878(void);
extern "C" void func_020447f8(void);

static inline Fx32 ReadFx(u32 **s) {
    return Fx32(ReadU32(s));
}

static inline Elem *Get(Owner *o, s32 i) {
    switch (o->type) {
        case 0:
            return &((E24 *) o->arr)[i];
        case 4:
            return &((E30 *) o->arr)[i];
        case 5:
            return &((E24 *) o->arr)[i];
        case 3:
            return &((E24 *) o->arr)[i];
    }
    return 0;
}

extern "C" s32 func_02044a8c(Owner *o, u32 **s, s32 n) {
    void *p;
    s32 i;
    switch (o->type) {
        case 0:
            p = func_02112110(func_02046880(n * 0x24, 3, 4), n, 0x24, 0, (void *) func_0204499c, 0);
            break;
        case 4:
            p = func_02112110(func_02046880(n * 0x30, 3, 4), n, 0x30, 0, (void *) func_020448f8, 0);
            break;
        case 5:
            p = func_02112110(func_02046880(n * 0x24, 3, 4), n, 0x24, 0, (void *) func_02044878, 0);
            break;
        case 3:
            p = func_02112110(func_02046880(n * 0x24, 3, 4), n, 0x24, 0, (void *) func_020447f8, 0);
            break;
        default:
            p = 0;
            break;
    }
    o->arr = p;
    for (i = 0; i < n; i++) {
        Elem *e = Get(o, i);
        e->x    = ReadFx(s);
        e->y    = ReadFx(s);
        e->z    = ReadFx(s);
        e->Load(s);
        o->count++;
    }
    return 1;
}
