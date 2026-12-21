/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02015360Fx {
    s32 v;
} Func02015360Fx;

static inline void Func02015360Init(Func02015360Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Func02015360Get(Func02015360Fx b) {
    return b.v;
}

void func_02015360(s32 *arg0) {
    Func02015360Fx x;
    Func02015360Fx y;
    Func02015360Fx z;
    Func02015360Init(&x, 0);
    arg0[0] = Func02015360Get(x);
    Func02015360Init(&y, 0);
    arg0[1] = Func02015360Get(y);
    Func02015360Init(&z, 0);
    arg0[2] = Func02015360Get(z);
}
