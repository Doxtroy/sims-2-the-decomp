/* compiler: 1.2/sp2p3 -pragma "opt_loop_invariants off" */
#include "m2c.h"

typedef unsigned long size_t;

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

struct Elem {
    Fx32 x, y, z, w;
    Fx32 s;
    u8 f;
    Elem() :
        x(0),
        y(0),
        z(0),
        w(0) {}
};

struct Mgr {
    u8 *owner;
    Elem e[7];
    u8 pad[2];
    u8 ae;
    u8 af;
    u8 pad2[4];
    s32 b4;
};

extern "C" {
extern Mgr *data_0213e704;
extern u8 *data_0213e708;
extern u8 data_02125b9c[];
extern u8 data_02125bb8[][2];
void *func_0204688c(size_t size, s32 a, s32 b);
void *func_02046880(size_t size, s32 a, s32 b);
void func_02046384(void *p, s32 v, s32 n);
void func_020bbcf0(u8 *p, s32 a, u8 *b, s32 c, s32 d, s32 e);
}

inline void *operator new(size_t size, s32 a, s32 b) {
    return func_0204688c(size, a, b);
}
inline void *operator new[](size_t size, s32 a, s32 b) {
    return func_02046880(size, a, b);
}

extern "C" void func_020af850(u8 *owner) {
    s32 i;
    Elem *e;
    Fx32 x, y, z, w, s;

    data_0213e704 = new(3, 4) Mgr;
    func_02046384(data_0213e704, 0, sizeof(Mgr));
    data_0213e708 = new(3, 4) u8[0x1000];
    func_02046384(data_0213e708, 0, 0x1000);
    data_0213e704->owner = owner;
    func_020bbcf0(data_0213e704->owner + 0x1a4, 1, data_02125b9c, 8, 0, 0);
    data_0213e704->b4 = 200;
    data_0213e704->ae = 0x40;
    data_0213e704->af = 0x70;
    z.v               = 0;
    w.v               = 0;
    s.v               = 0x8000;
    for (i = 0; i < 7; i++) {
        e    = &data_0213e704->e[i];
        x.v  = data_02125bb8[i][0] << 12;
        e->x = x;
        y.v  = data_02125bb8[i][1] << 12;
        e->y = y;
        e->z = z;
        e->w = w;
        e->f = (s32) ((i == 0) ? (char *) 0 : (char *) 1);
        e->s = s;
    }
}
