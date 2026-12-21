/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0201f134Fx {
    s32 v;
} Func0201f134Fx;

typedef struct Func0201f134Vec {
    Func0201f134Fx x;
    Func0201f134Fx y;
    Func0201f134Fx z;
} Func0201f134Vec;

typedef struct Func0201f134Out {
    s32 x;
    s32 y;
    s32 z;
} Func0201f134Out;

static inline s32 Func0201f134Get(Func0201f134Fx b) {
    return b.v;
}

void func_0201f134(void *arg0, void *arg1) {
    Func0201f134Out *dst = arg0;
    Func0201f134Vec *src = arg1;

    dst->x = Func0201f134Get(src->x);
    dst->y = Func0201f134Get(src->y);
    dst->z = Func0201f134Get(src->z);
}
