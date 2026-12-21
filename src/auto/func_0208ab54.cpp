/* compiler: 1.2/sp2p3 -pragma "inline_max_size(10000)" */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    bool operator==(const Fx32 &b) const {
        return v == b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};
struct S16 {
    u16 v;
};
struct A16 {
    u16 a;
    u16 b;
};
struct B8 {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
};

struct VObj;
struct VTbl {
    void (*f0)(VObj *);
    void (*f1)(VObj *);
};
struct VObj {
    VTbl *vt;
};

struct Ent {
    u16 id;
    u8 xa;
    u8 delay;
    u8 pad[12];
};

struct Env {
    Fx32 t;
    Fx32 speed;
    u8 pad8[8];
    VObj *obj;
    u8 cur;
    u8 prev;
    u8 pad16[6];
    u16 id;
    u8 alpha;
    u8 delay;
    u8 frame;
    u8 count;
    u8 kind;
    u8 next;
    Fx32 speed0;
};

extern "C" {
extern Ent data_0213349c[];
extern u8 data_021334a0[];
extern Fx32 data_0213e584;
extern S16 data_021229a8;

void func_0203d078(s32);
void *func_0204688c(s32, s32, s32);
VObj *func_0207174c(void *);
void func_0204ef3c(s32, s32);
void func_0204eef0(u16, u16);
void func_0203de9c(S16, s32, s32, s32, s32, s32, s32, A16, B8, s32);
void func_0203d208(s32, S16);
}

static inline void Release(VObj *p) {
    if (p != 0) {
        p->vt->f1(p);
    }
}

static inline void Show(Env *o, B8 b) {
    A16 h;
    u16 *ph;
    S16 bg;
    ph    = (u16 *) &h;
    ph[0] = 0;
    ph[1] = 0;
    bg    = data_021229a8;
    func_0203de9c(bg, o->id, 1, 0, 0xf0, 0, 0x10, h, b, 0x100);
    func_0203d208(3, bg);
}

static inline void Load(Env *o, u8 idx) {
    o->id    = data_0213349c[idx].id;
    o->delay = data_0213349c[idx].delay;
    o->frame = 0;
    o->count = o->delay;
    if (o->id == 0xffff) {
        func_0203d078(3);
        o->alpha = 0;
    } else {
        B8 b;
        func_0203d078(3);
        func_0204ef3c(8, 1);
        func_0204eef0(0, 0x10);
        b.a = 0;
        b.b = 0;
        b.c = 0x20;
        b.d = 0x20;
        Show(o, b);
    }
}

static inline void Apply(Env *o, u8 idx) {
    u8 k;

    Load(o, idx);
    k = data_021334a0[idx * 16];
    if (k == o->kind) {
        return;
    }
    if (o->obj != 0) {
        Release(o->obj);
        o->obj = 0;
    }
    switch (k) {
        case 0: {
            void *p = func_0204688c(0x308, 3, 4);
            if (p != 0) {
                p = func_0207174c(p);
            }
            o->obj = (VObj *) p;
        } break;
        case 1:
            break;
    }
    o->kind = k;
}

static inline void Start(Env *o, u8 idx, Fx32 s) {
    o->prev  = o->cur;
    o->cur   = idx;
    o->t     = Fx32(0);
    o->speed = s;
    if (o->id == 0xffff || o->alpha == 0) {
        Load(o, idx);
    }
}

extern "C" void func_0208ab54(Env *o, u8 idx, Fx32 s) {
    if (s == data_0213e584) {
        if (idx == o->prev) {
            return;
        }
        o->prev = idx;
        o->cur  = idx;
        o->next = idx;
        o->t    = Fx32(0x1000);
        Apply(o, idx);
    } else {
        if (o->t < Fx32(0x1000)) {
            o->next   = idx;
            o->speed0 = s;
            return;
        }
        Start(o, idx, s);
    }
}
