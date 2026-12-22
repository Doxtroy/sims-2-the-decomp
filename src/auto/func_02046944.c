/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02046944Fx {
    s32 v;
} Func02046944Fx;

typedef struct Func02046944Entry {
    u8 unk_00[8];
    s16 unk_08;
    s16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
} Func02046944Entry;

typedef struct Func02046944Obj {
    u8 unk_00[0x50];
    s32 unk_50;
    s32 unk_54;
} Func02046944Obj;

typedef struct Func02046944Mgr {
    Func02046944Obj **unk_00;
    u16 unk_04;
    u16 unk_06;
} Func02046944Mgr;

void *func_0204688c(s32 size, s32 a, s32 b);
void *func_020170c4(void *p, s32 n);
void func_02049b00(void *p, s32 v);
void func_02016708(void *p, Func02046944Entry *e);
void func_020165bc(void *p, s32 v);

static inline void Func02046944Init(Func02046944Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Func02046944Get(Func02046944Fx b) {
    return b.v;
}

void func_02046944(Func02046944Mgr *o, Func02046944Entry *e, u32 n) {
    Func02046944Fx x;
    Func02046944Fx y;
    u32 i;
    s32 base;
    void *p;
    Func02046944Entry *ent;

    ent  = e;
    base = o->unk_06;
    for (i = 0; i < n; i++) {
        p = func_0204688c(0x74, 0, 4);
        if (p != NULL) {
            p = func_020170c4(p, o->unk_06);
        }
        o->unk_00[base + i] = p;
        func_02049b00(o->unk_00[base + i], ent->unk_0D);
        func_02016708(o->unk_00[base + i], e + i);
        func_020165bc(o->unk_00[base + i], ent->unk_0C);
        Func02046944Init(&x, ent->unk_08 << 12);
        o->unk_00[base + i]->unk_50 = Func02046944Get(x);
        Func02046944Init(&y, ent->unk_0A << 12);
        o->unk_00[base + i]->unk_54 = Func02046944Get(y);
        o->unk_06++;
        ent++;
    }
}
