/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        Fx32 r;
        r.v = v + b.v;
        return r;
    }
};

struct XY {
    Fx32 x;
    Fx32 y;
};

struct Spr {
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
    u8 pad58[0xc];
    Fx32 z;
};

struct O {
    u8 pad[0x2e8];
    s32 f2e8;
    u16 f2ec;
    u8 f2ee;
    u8 pad2ef[0x304 - 0x2ef];
    u8 f304;
    u8 pad305[0x338 - 0x305];
    Spr *sub[5];
    u8 pad34c[0x3ac - 0x34c];
    Spr *f3ac;
};

extern "C" {
void *func_0204688c(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049b00(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
extern s32 data_027e0000;
extern u8 data_0212f960[];
extern u8 data_021177c4[];
extern XY data_02139254[];

void func_02007810(O *o, s32 id, u32 n, u8 flag) {
    void *p;
    u8 i;

    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    o->f304 = flag;
    if (o->f3ac != NULL) {
        ((V *) o->f3ac)->f1();
    }
    p = func_0204688c(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->f3ac = (Spr *) p;
    func_02049b00(o->f3ac, 1);
    func_02016708(o->f3ac, data_0212f960);
    func_020168a4(o->f3ac, 1);
    *(u32 *) ((u8 *) o->f3ac + 4) &= ~1;
    for (i = 0; i < 5; i++) {
        if (o->sub[i] != 0) {
            if (o->sub[i] != 0) {
                ((V *) o->sub[i])->f1();
            }
            o->sub[i] = 0;
        }
        if (i < n) {
            p = func_0204688c(0x74, 0, 4);
            if (p != NULL) {
                p = func_020170c4(p, 0);
            }
            o->sub[i] = (Spr *) p;
            if (o->f304 == 0) {
                func_02049b00(o->sub[i], 1);
            } else {
                func_02049b00(o->sub[i], 2);
            }
            func_02016708(o->sub[i], data_021177c4 + id * 8);
            o->sub[i]->x = data_02139254[i].x;
            o->sub[i]->y = data_02139254[i].y + Fx32(0xb9000);
            o->sub[i]->z = Fx32(-0x4000);
        } else {
            o->sub[i] = 0;
        }
    }
    o->f2e8 = -1;
    o->f2ec = id;
    o->f2ee = 0;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}
}
