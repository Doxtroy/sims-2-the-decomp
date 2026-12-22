/* compiler: 1.2/sp2p3 */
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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct U16One {
    u16 a;
};

struct Bits {
    u32 pad0 : 8;
    u32 mode : 2;
    u32 pad1 : 22;
};

struct Model {
    virtual void f0();
    virtual void Release();
    u8 pad4[0xc];
    Bits bits;
};

struct Def {
    u8 x;
    u8 y;
    u8 pad2[4];
    u16 x6;
    u8 x8[8];
    u8 x10[8];
    u16 x18;
    u8 pad1a[2];
    Fx32 scale;
};

struct Ent {
    Model *model;
    void *pal;
    s32 f8;
    u16 t;
    u8 id;
    u8 pad;
};

struct Obj {
    u8 pad0[0x28];
    Ent ent[3];
    u8 pad58[0x120 - 0x58];
    u8 buf[0xc000];
    u8 padc120[0xc9f4 - 0xc120];
    u8 c9f4;
    u8 c9f5;
    u8 c9f6;
    u8 padc9f7[0xca0e - 0xc9f7];
    u8 ca0e;
    u8 ca0f;
    u8 ca10;
};

extern "C" {
extern u16 data_ov000_0214e484;
extern Def data_ov000_0214e6f8[];
void func_0204eed8(s32, s32);
void func_0204ee8c(u16, u16);
void func_0203d0ac(s32);
void func_0203d23c(s32, U16One);
void func_0203d190(s32, U16One);
void func_0204450c(u16);
void func_0203f8e0(void *);
void func_02046858(void *);
void func_ov000_0214a430(Obj *, s32);
void func_02046398(void *, s32, s32);
void func_02016700(Model *, void *);
void func_02015570(Model *, Fx32, Fx32, s32);
void func_020154dc(Model *, Fx32, Fx32, s32);

static inline void SetPos2(Model *m, const Fx32 &p) {
    Fx32 q = p;
    func_020154dc(m, q, q, 0x20);
}

static inline void SetPos(Model *m, Fx32 p) {
    SetPos2(m, p);
}

void func_ov000_0214beb8(Obj *o) {
    u16 c;
    Ent *e;
    s32 v;
    u32 i;
    void *p;
    s32 j;
    Def *d;

    if (o->ca0e == 0) {
        if (o->ca0f == 0) {
            o->c9f4 = 4;
            func_0204eed8(6, 0x18);
            func_0204ee8c(0x10, 0);
            func_0203d0ac(1);
            c = data_ov000_0214e484;
            func_0203d23c(2, *(U16One *) &c);
            func_0203d190(1, *(U16One *) &c);
            o->ca10 = 0x80;
            for (i = 0; i < 3; i++) {
                e = &o->ent[i];
                if (e->id != 5) {
                    if (e->model != 0) {
                        if (e->model != 0) {
                            e->model->Release();
                        }
                        e->model = 0;
                    }
                    if (e->pal != 0) {
                        func_0204450c(data_ov000_0214e6f8[e->id].x18);
                        p = e->pal;
                        if (p != 0) {
                            func_0203f8e0(p);
                            func_02046858(p);
                        }
                        e->pal = 0;
                    }
                    if (e->f8 != 0) {
                        func_0204450c(data_ov000_0214e6f8[e->id].x6);
                        e->f8 = 0;
                    }
                    e->id = 5;
                }
            }
            o->c9f6++;
            func_ov000_0214a430(o, o->c9f6);
            func_02046398(o->buf, 0, 0xc000);
            return;
        }
        o->ca0f -= 4;
        v = o->ca0f >> 3;
        func_0204ee8c(v, 0x10 - v);
        return;
    }
    o->ca0e--;
    if (o->ca0e != 0) {
        return;
    }
    for (j = 0; j < 3; j++) {
        e = &o->ent[j];
        if (e->id != 5 && e->t >= 0xa00) {
            d = &data_ov000_0214e6f8[e->id];
            func_02016700(e->model, d->x10);
            {
                Fx32 s = d->scale * Fx32(0xccc);
                func_02015570(e->model, s, s, 0);
            }
            SetPos(e->model, d->scale * Fx32(0x28));
            e->model->bits.mode = 3;
        }
    }
}
}
