/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02018520Fx {
    s32 v;
} Func02018520Fx;

typedef struct Func02018520Obj {
    u8 unk_00[0x18];
    u16 unk_18;
    u8 unk_1A[0x50 - 0x1A];
    s32 unk_50;
    s32 unk_54;
} Func02018520Obj;

static inline void Func02018520Init(Func02018520Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Func02018520Get(Func02018520Fx b) {
    return b.v;
}

void func_02018520(u8 *arg0, s32 arg1, s32 arg2) {
    Func02018520Obj *obj = (Func02018520Obj *) arg0;
    Func02018520Fx x;
    Func02018520Fx y;
    s32 w;
    s32 h;
    u32 t;

    t = obj->unk_18;
    w = arg1 - (s32) (t >> 1);
    w = w << 12;
    h = arg2 << 12;
    Func02018520Init(&x, w);
    obj->unk_50 = Func02018520Get(x);
    Func02018520Init(&y, h);
    obj->unk_54 = Func02018520Get(y);
}
