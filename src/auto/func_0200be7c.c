/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0200be7cFx {
    s32 v;
} Func0200be7cFx;

typedef struct Func0200be7cObj {
    u8 unk_00[0x18];
    Func0200be7cFx unk_18;
    Func0200be7cFx unk_1C;
} Func0200be7cObj;

static inline void Func0200be7cInit(Func0200be7cFx *p, s32 v) {
    p->v = v;
}

static inline s32 Func0200be7cGet(Func0200be7cFx b) {
    return b.v;
}

void func_0200be7c(s32 *arg0, s32 *arg1) {
    Func0200be7cObj *o = (Func0200be7cObj *) arg0;
    Func0200be7cFx a;
    Func0200be7cFx b;
    Func0200be7cFx c;

    Func0200be7cInit(&a, -o->unk_1C.v);
    arg1[0] = Func0200be7cGet(a);
    arg1[1] = Func0200be7cGet(o->unk_1C);
    Func0200be7cInit(&b, -o->unk_18.v);
    arg1[2] = Func0200be7cGet(b);
    arg1[3] = Func0200be7cGet(o->unk_18);
    Func0200be7cInit(&c, -o->unk_1C.v);
    arg1[4] = Func0200be7cGet(c);
    arg1[5] = Func0200be7cGet(o->unk_1C);
}
