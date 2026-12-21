/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02017E68Fx {
    s32 v;
} Func02017E68Fx;

typedef struct Func02017E68Vec {
    Func02017E68Fx x;
    Func02017E68Fx y;
} Func02017E68Vec;

typedef struct Func02017E68Obj {
    u8 unk_00[0x94];
    Func02017E68Fx unk_94;
    Func02017E68Fx unk_98;
    Func02017E68Fx unk_9C;
    Func02017E68Fx unk_A0;
    u8 unk_A4[4];
    u8 unk_A8;
} Func02017E68Obj;

static inline void Func02017E68Set(Func02017E68Fx *d, Func02017E68Fx s) {
    d->v = s.v;
}

static inline s32 Func02017E68Get(const Func02017E68Fx *p) {
    return p->v;
}

void func_02017e68(void *arg0, u8 arg1, Func02017E68Vec a0, Func02017E68Vec b0) {
    Func02017E68Obj *o = (Func02017E68Obj *) arg0;

    o->unk_A8 = arg1;
    if (o->unk_A8 & 1) {
        if (Func02017E68Get(&a0.y) < b0.y.v) {
            Func02017E68Set(&o->unk_94, a0.x);
            o->unk_98 = b0.x;
            Func02017E68Set(&o->unk_9C, a0.y);
            o->unk_A0 = b0.y;
        } else {
            o->unk_94 = b0.x;
            Func02017E68Set(&o->unk_98, a0.x);
            o->unk_9C = b0.y;
            Func02017E68Set(&o->unk_A0, a0.y);
        }
    } else {
        if (Func02017E68Get(&a0.x) < b0.x.v) {
            Func02017E68Set(&o->unk_94, a0.x);
            o->unk_98 = b0.x;
            Func02017E68Set(&o->unk_9C, a0.y);
            o->unk_A0 = b0.y;
        } else {
            o->unk_94.v = b0.x.v;
            Func02017E68Set(&o->unk_98, a0.x);
            o->unk_9C = b0.y;
            Func02017E68Set(&o->unk_A0, a0.y);
        }
    }
}
