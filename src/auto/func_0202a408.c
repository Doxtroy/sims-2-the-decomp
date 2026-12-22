/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0202a408Fx {
    u32 v;
} Func0202a408Fx;

typedef struct Func0202a408Vec {
    Func0202a408Fx x;
    Func0202a408Fx y;
    Func0202a408Fx z;
} Func0202a408Vec;

static inline u32 Func0202a408Get(Func0202a408Fx b) {
    return b.v;
}

void func_0202a408(Func0202a408Vec *arg0, Func0202a408Vec *arg1) {
    arg0->x.v = Func0202a408Get(arg1->x);
    arg0->y.v = Func0202a408Get(arg1->y);
    arg0->z.v = Func0202a408Get(arg1->z);
}
