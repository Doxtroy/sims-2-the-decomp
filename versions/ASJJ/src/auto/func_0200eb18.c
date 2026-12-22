/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a, b;
} P2;
typedef struct {
    P2 p[4];
} T8;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    u16 a[4];
} H4;

typedef struct S1a4 {
    u32 unk0;
    u8 *res;
} S1a4;

typedef struct Obj {
    u8 pad0[0xa];
    u16 state;
    u8 pad1[0x14c - 0xc];
    u8 f14c[0x1a4 - 0x14c];
    S1a4 s1a4;
    u8 pad2[0x220 - 0x1ac];
    u16 f220;
    u16 f222;
    u16 f224;
    u16 f226;
    u16 f228;
    u16 f22a;
    u16 f22c;
    u16 f22e;
    u16 f230;
    u16 f232;
    u16 f234;
    u16 f236;
    u8 pad3[0x23c - 0x238];
    u8 b23c[4];
    u8 b240;
} Obj;

extern void func_020b8ad8(void *, u32, s32);
extern s32 func_0204454c(s32);
extern void func_020bb91c(void *, s32, s32, s32, s32);
extern void func_0200dc20(Obj *, s32, s32);
extern void func_0200f6b4(Obj *, s32);
extern void func_0200f1cc(Obj *, s32);
extern u8 data_0212f6b8[];
extern u8 data_0212f6e8[];
extern u8 data_0212f708[];
extern H4 data_0212f6c4;
extern H4 data_0212f6bc;

static inline u8 GetB(s32 i) {
    B4 t = *(B4 *) data_0212f6b8;
    return ((u8 *) &t)[i];
}

static inline void SetBase(Obj *o) {
    T8 t1;
    T8 t2;
    u32 idx;
    s32 r;

    t1  = *(T8 *) data_0212f708;
    t2  = *(T8 *) data_0212f6e8;
    idx = (u8) (o->b23c[0] - GetB(0));
    r   = ((u16 *) &t2)[idx];
    if (o->state == 0x3a) {
        r = ((u16 *) &t1)[idx];
    }
    r = func_0204454c(r);
    func_020bb91c(&o->s1a4, 0, r, 0x1000, 0);
}

static inline void Set220(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f220 == v) {
        return;
    }
    o->f220 = v;
    func_020bb91c(&o->s1a4, 1, func_0204454c(v), 0x1000, 0);
}

static inline void Set224(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f224 == v) {
        return;
    }
    o->f224 = v;
    func_020bb91c(&o->s1a4, 2, func_0204454c(v), 0x1000, 0);
}

static inline void Set222(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f222 == v) {
        return;
    }
    o->f222 = v;
    func_020bb91c(&o->s1a4, 3, func_0204454c(v), 0x1000, 0);
}

static inline void Set232(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f232 == v) {
        return;
    }
    o->f232 = v;
    func_0200dc20(o, 1, 0x796);
}

static inline void Set234(Obj *o, u16 v, s32 force) {
    s32 id;
    if (force == 0 && o->f234 == v) {
        return;
    }
    o->f234 = v;
    if (v == 0xFFFF) {
        return;
    }
    id = 0x796;
    if ((u32) v >= 8U) {
        id = 0x798;
    } else if ((u32) v > 3U) {
        id = 0x797;
    }
    func_0200dc20(o, 2, id);
}

static inline void Set236(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f236 == v) {
        return;
    }
    o->f236 = v;
    func_0200dc20(o, 0, 0x607);
}

static inline void Set226(Obj *o, u16 v, s32 force) {
    H4 tbl;
    if (force == 0 && o->f226 == v) {
        return;
    }
    o->f226                     = v;
    tbl                         = data_0212f6c4;
    *(volatile u16 *) 0x4000280 = 0;
    *(volatile u32 *) 0x4000290 = v;
    *(volatile u64 *) 0x4000298 = 5;
    while (*(volatile u16 *) 0x4000280 & 0x8000) {
    }
    func_0200dc20(o, 3, tbl.a[*(volatile s32 *) 0x40002a0]);
}

static inline void Set228(Obj *o, u16 v, s32 force) {
    H4 tbl;
    if (force == 0 && o->f228 == v) {
        return;
    }
    o->f228                     = v;
    tbl                         = data_0212f6c4;
    *(volatile u16 *) 0x4000280 = 0;
    *(volatile u32 *) 0x4000290 = v;
    *(volatile u64 *) 0x4000298 = 5;
    while (*(volatile u16 *) 0x4000280 & 0x8000) {
    }
    func_0200dc20(o, 4, tbl.a[*(volatile s32 *) 0x40002a0]);
}

static inline void Set22a(Obj *o, u16 v, s32 force) {
    H4 tbl;
    if (force == 0 && o->f22a == v) {
        return;
    }
    o->f22a = v;
    if (v == 0xFFFF) {
        return;
    }
    tbl                         = data_0212f6bc;
    *(volatile u16 *) 0x4000280 = 0;
    *(volatile u32 *) 0x4000290 = v;
    *(volatile u64 *) 0x4000298 = 8;
    while (*(volatile u16 *) 0x4000280 & 0x8000) {
    }
    func_0200dc20(o, 5, tbl.a[*(volatile s32 *) 0x40002a0]);
}

static inline void Set22c(Obj *o, u16 v, s32 force) {
    H4 tbl;
    if (force == 0 && o->f22c == v) {
        return;
    }
    o->f22c = v;
    if (v == 0xFFFF) {
        return;
    }
    tbl                         = data_0212f6c4;
    *(volatile u16 *) 0x4000280 = 0;
    *(volatile u32 *) 0x4000290 = v;
    *(volatile u64 *) 0x4000298 = 5;
    while (*(volatile u16 *) 0x4000280 & 0x8000) {
    }
    func_0200dc20(o, 6, tbl.a[*(volatile s32 *) 0x40002a0]);
}

static inline void Set22e(Obj *o, u16 v, s32 force) {
    H4 tbl;
    if (force == 0 && o->f22e == v) {
        return;
    }
    o->f22e = v;
    if (v == 0xFFFF) {
        return;
    }
    tbl                         = data_0212f6c4;
    *(volatile u16 *) 0x4000280 = 0;
    *(volatile u32 *) 0x4000290 = v;
    *(volatile u64 *) 0x4000298 = 5;
    while (*(volatile u16 *) 0x4000280 & 0x8000) {
    }
    func_0200dc20(o, 7, tbl.a[*(volatile s32 *) 0x40002a0]);
}

static inline void Set230(Obj *o, u16 v, s32 force) {
    H4 tbl;
    if (force == 0 && o->f230 == v) {
        return;
    }
    o->f230 = v;
    if (v == 0xFFFF) {
        return;
    }
    tbl                         = data_0212f6c4;
    *(volatile u16 *) 0x4000280 = 0;
    *(volatile u32 *) 0x4000290 = v;
    *(volatile u64 *) 0x4000298 = 5;
    while (*(volatile u16 *) 0x4000280 & 0x8000) {
    }
    func_0200dc20(o, 8, tbl.a[*(volatile s32 *) 0x40002a0]);
}

static inline void Dispatch(Obj *o, s32 arg1) {
    if (o->state == 0x39) {
        func_0200f6b4(o, arg1);
        return;
    }
    func_0200f1cc(o, arg1);
}

static inline u8 GetCount(S1a4 *s) {
    u8 *p = s->res;
    return *(p + *(s32 *) (p + *(u16 *) (p + 0xe) + 0xc) + 0x17);
}

void func_0200eb18(Obj *o) {
    u32 i;
    s32 j;
    S1a4 *s;

    if ((u16) (o->state + 0xffc5) <= 1) {
        return;
    }
    s = &o->s1a4;
    for (i = 0; i < GetCount(s); i++) {
        func_020b8ad8(o->f14c, i, 0);
    }
    for (j = 0; j < 4; j++) {
        func_020b8ad8(o->f14c, o->b23c[j], 1);
    }
    SetBase(o);
    if (o->f220 != 0xFFFF) {
        Set220(o, o->f220, 1);
    }
    if (o->f232 != 0xFFFF) {
        if (o->f234 == 0xFFFF) {
            Set232(o, o->f232, 1);
        } else {
            Set234(o, o->f234, 1);
        }
    }
    if (o->f236 != 0xFFFF) {
        Set236(o, o->f236, 1);
    }
    if (o->f224 != 0xFFFF) {
        Set224(o, o->f224, 1);
    }
    if (o->f222 != 0xFFFF) {
        Set222(o, o->f222, 1);
    }
    if (o->b240 != 0) {
        Dispatch(o, o->b240);
        return;
    }
    if (o->f226 != 0xFFFF) {
        Set226(o, o->f226, 1);
    }
    if (o->f228 != 0xFFFF) {
        Set228(o, o->f228, 1);
    }
    if (o->f22a != 0xFFFF) {
        Set22a(o, o->f22a, 1);
    }
    if (o->f22c != 0xFFFF) {
        Set22c(o, o->f22c, 1);
    }
    if (o->f22e != 0xFFFF) {
        Set22e(o, o->f22e, 1);
    }
    if (o->f230 != 0xFFFF) {
        Set230(o, o->f230, 1);
    }
}
