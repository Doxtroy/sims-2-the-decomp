/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02085fa0Fx {
    s32 v;
} Func02085fa0Fx;

typedef struct Func02085fa0Vec {
    Func02085fa0Fx x;
    Func02085fa0Fx y;
    Func02085fa0Fx z;
} Func02085fa0Vec;

static inline s32 Func02085fa0Get(Func02085fa0Fx b) {
    return b.v;
}

void func_02085fa0(s32 *arg0, s32 *arg1) {
    Func02085fa0Vec *src = (Func02085fa0Vec *) arg1;

    arg0[0] = Func02085fa0Get(src->x);
    arg0[1] = Func02085fa0Get(src->y);
    arg0[2] = Func02085fa0Get(src->z);
}
