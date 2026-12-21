/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02049028Fx {
    s32 v;
} Func02049028Fx;

typedef struct Func02049028Vec {
    Func02049028Fx x;
    Func02049028Fx y;
    Func02049028Fx z;
} Func02049028Vec;

typedef struct Func02049028Obj {
    u8 unk_00[0xD];
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    u8 unk_10;
    Func02049028Vec unk_14;
    Func02049028Vec unk_20;
    Func02049028Vec unk_2C;
    Func02049028Vec unk_38;
} Func02049028Obj;

static inline void Func02049028Init(Func02049028Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Func02049028Get(Func02049028Fx b) {
    return b.v;
}

void func_02049028(void *arg0) {
    Func02049028Obj *obj = arg0;
    Func02049028Fx x0;
    Func02049028Fx y0;
    Func02049028Fx x1;
    Func02049028Fx y1;
    Func02049028Fx x2;
    Func02049028Fx y2;
    Func02049028Fx x3;
    Func02049028Fx y3;

    obj->unk_14.x.v = 0;
    obj->unk_14.y.v = 0;
    obj->unk_14.z.v = 0;
    obj->unk_20.x.v = 0;
    obj->unk_20.y.v = 0;
    obj->unk_20.z.v = 0;
    obj->unk_2C.x.v = 0;
    obj->unk_2C.y.v = 0;
    obj->unk_2C.z.v = 0;
    obj->unk_38.x.v = 0;
    obj->unk_38.y.v = 0;
    obj->unk_38.z.v = 0;
    obj->unk_0D     = 0;
    obj->unk_0E     = 0;
    obj->unk_0F     = 1;
    obj->unk_10     = 1;

    Func02049028Init(&x0, 0);
    obj->unk_14.x.v = Func02049028Get(x0);
    Func02049028Init(&y0, 0);
    obj->unk_14.y.v = Func02049028Get(y0);
    Func02049028Init(&x1, 0);
    obj->unk_20.x.v = Func02049028Get(x1);
    Func02049028Init(&y1, 0);
    obj->unk_20.y.v = Func02049028Get(y1);
    Func02049028Init(&x2, 0x100000);
    obj->unk_2C.x.v = Func02049028Get(x2);
    Func02049028Init(&y2, 0xC0000);
    obj->unk_2C.y.v = Func02049028Get(y2);
    Func02049028Init(&x3, 0x100000);
    obj->unk_38.x.v = Func02049028Get(x3);
    Func02049028Init(&y3, 0xC0000);
    obj->unk_38.y.v = Func02049028Get(y3);
}
