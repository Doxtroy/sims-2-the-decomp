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
};

struct Model {
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
};

struct Def {
    u8 x;
    u8 y;
    u8 pad[4];
    u16 x6;
    u8 x8[0x10];
    u16 x18;
    u8 pad2[6];
};

struct Ent {
    Model *model;
    void *x2c;
    s32 x30;
    u16 x34;
    s8 id;
    u8 x37;
};

struct Obj {
    u8 pad[0x28];
    Ent ent[3];
};

typedef u16 Pal[16];

extern "C" {
extern s8 data_ov000_0214e4a4[][3];
extern Def data_ov000_0214e6f8[];
extern s32 data_027e0000;
extern u8 data_ov000_0214e6c0[];

void *func_020468a0(u32 size, s32 heap, s32 align);
Model *func_020170bc(void *, s32);
void func_02049b14(Model *, s32);
void func_02016700(Model *, void *);
void func_0201689c(Model *, s32);
s32 func_020445ec(u16);
void *func_0203f920(void *, u16 *, s32, void *, Fx32);
}

extern "C" void func_ov000_0214a430(Obj *o, s32 n) {
    s32 i;
    Def *d;
    void *p;
    s8 id;
    void *q;

    for (i = 0; i < 3; i++) {
        id = data_ov000_0214e4a4[n][i];
        if (id != -1) {
            d            = &data_ov000_0214e6f8[id];
            o->ent[i].id = id;
            p            = func_020468a0(0x74, 0, 4);
            if (p != 0) {
                p = func_020170bc(p, 0);
            }
            o->ent[i].model    = (Model *) p;
            o->ent[i].model->x = Fx32(d->x << 12);
            o->ent[i].model->y = Fx32(d->y << 12);
            func_02049b14(o->ent[i].model, i + 7);
            func_02016700(o->ent[i].model, d->x8);
            func_0201689c(o->ent[i].model, 3);
            q = func_020468a0(0x18, 3, 4);
            if (q != 0) {
                q = func_0203f920(q, &((Pal *) (0x5000200 + (data_027e0000 << 10)))[i + 7][1], func_020445ec(d->x18) + 2,
                                  data_ov000_0214e6c0, Fx32(0));
            }
            o->ent[i].x2c = q;
            o->ent[i].x30 = func_020445ec(d->x6);
            o->ent[i].x34 = 0;
            o->ent[i].x37 = 0;
        } else {
            o->ent[i].id = 5;
        }
    }
}
