/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a, b;
} P2;
typedef struct {
    P2 p[4];
} T8;
typedef struct {
    u8 a[4];
} B4;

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
    u8 pad3[0x23c - 0x22a];
    u8 b23c[4];
    u8 b240;
} Obj;

extern void func_020b8fa4(void *, u32, s32);
extern s32 func_0204456c(s32);
extern void func_020bbcf0(void *, s32, s32, s32, s32, s32);
extern s32 func_02044538(s32);
extern void func_020bbde8(void *, s32, s32, s32, s32);
extern B4 data_0212fbb8;
extern T8 data_0212fbe8;
extern T8 data_0212fc08;
extern T8 data_0212fbf8;

static inline u8 GetB(s32 i) {
    B4 t = data_0212fbb8;
    return t.a[i];
}

static inline u8 Cur(Obj *o, s32 i) {
    return o->b23c[i] - GetB(i);
}

static inline void SetBase(Obj *o) {
    T8 t1;
    T8 t2;
    u32 idx;
    s32 r;

    t1  = data_0212fc08;
    t2  = data_0212fbe8;
    idx = Cur(o, 0);
    r   = ((u16 *) &t2)[idx];
    if (o->state == 0x3a) {
        r = ((u16 *) &t1)[idx];
    }
    r = func_02044538(r);
    func_020bbde8(&o->s1a4, 0, r, 0x1000, 0);
}

static inline void Set222(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f222 == v) {
        return;
    }
    o->f222 = v;
    func_020bbde8(&o->s1a4, 3, func_02044538(v), 0x1000, 0);
}

static inline void Set224(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f224 == v) {
        return;
    }
    o->f224 = v;
    func_020bbde8(&o->s1a4, 2, func_02044538(v), 0x1000, 0);
}

static inline u8 At(B4 t, s32 i) {
    return t.a[i];
}

static inline u8 Rel(Obj *o, B4 *t, s32 i) {
    return o->b23c[i] - At(*t, i);
}

static inline void Put(Obj *o, s32 i, u8 v) {
    func_020b8fa4(o->f14c, o->b23c[i], 0);
    o->b23c[i] = v;
    func_020b8fa4(o->f14c, o->b23c[i], 1);
}

static inline void Change(Obj *o, B4 t, s32 i, s32 n) {
    Put(o, i, t.a[i] + n);
}

static inline void SetFrame(Obj *o, s32 i, s32 n) {
    B4 t = data_0212fbb8;
    if (Rel(o, &t, i) != n) {
        Change(o, t, i, n);
    }
}

static inline void ChangeN(Obj *o, B4 t, s32 i, u8 n) {
    n += t.a[i];
    Put(o, i, n);
}

static inline void SetFrameN(Obj *o, s32 i, u8 n) {
    B4 t = data_0212fbb8;
    if (Rel(o, &t, i) != n) {
        ChangeN(o, t, i, n);
    }
}

void func_0200f1cc(Obj *o, s32 mode) {
    T8 tbl = data_0212fbf8;
    P2 *p  = tbl.p;
    s32 w;
    u8 n;

    if (o->state == 0x3a && mode == 2) {
        p = &tbl.p[2];
    }
    if ((u16) (mode + 0xffff) <= 1) {
        SetFrame(o, 1, 0);
        w = func_0204456c(p[0].b);
        func_020bbcf0(&o->s1a4, 3, w + 0xa0, mode == 1 ? 0xa0 : 0x60, 0xa0, 0);
        Set222(o, p[0].a, 1);
        o->f226 = 0xffff;
        n       = 3;
        if (mode == 2) {
            n = 1;
        }
        SetFrameN(o, 2, n);
        w = func_0204456c(p[1].b);
        if (mode == 1) {
            func_020bbcf0(&o->s1a4, 0, w + 0x120, 0xe0, 0x120, 0);
        } else {
            func_020bbcf0(&o->s1a4, 0, w + 0xa0, 0x160, 0xa0, 0);
        }
        Set224(o, p[1].a, 1);
        o->f228 = 0xffff;
        if (mode == 1) {
            SetFrame(o, 0, 7);
            func_020bbcf0(&o->s1a4, 0, func_0204456c(0x128d) + 0xa0, 0x80, 0xa0, 0);
            func_020bbde8(&o->s1a4, 0, func_02044538(0x128c), 0x1000, 0);
        } else {
            SetFrame(o, 0, 0);
            SetBase(o);
        }
    }
    o->b240 = mode;
}
