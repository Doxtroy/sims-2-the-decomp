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
    Fx32 operator-() const {
        return Fx32(-v);
    }
};

struct S8 {
    s32 *a;
    u16 b;
};

struct O {
    u8 p0[4];
    u8 sub[0x58];
    u8 *res;
    u8 p60[8];
    u8 *ent;
    S8 f6c;
    S8 f74;
    S8 f7c;
    S8 arr[4];
    s32 fa4;
    Fx32 fa8;
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    u16 rest : 8;
    u16 count;
    u16 cur;
    u16 last;
    u16 ids[5];
    u8 idx;
    u8 pending;
};

extern "C" {
extern Fx32 data_027e1108;
bool func_020b8da8(S8 *, Fx32, s32);
void func_020b9348(O *o, u32 id, u8 a2, s32 a3, u8 a4);
void func_020ee564(void *, s32 *);
void func_020b8e58(void *);

void func_020b96f8(O *o) {
    s32 i;
    S8 *e;

    if (o->b2) {
        Fx32 v = o->fa8;
        if (o->b3 == 1) {
            v = -v;
        }
        o->b0 = func_020b8da8(&o->f6c, v, o->b1 == 1);
        if (o->b0 && o->pending != 0) {
            func_020b9348(o, o->ids[o->idx], 0, 1, 0);
            o->idx++;
            o->idx = o->idx % 5;
            o->pending--;
        }
        if (o->b6 == 1) {
            if (o->f74.a != 0) {
                if (o->fa4 < 0x1000) {
                    o->fa4 += 0x400;
                    o->f74.a[1] = 0x1000 - o->fa4;
                    o->f6c.a[1] = o->fa4;
                } else {
                    o->f6c.a[1] = 0x1000;
                    func_020ee564(o->p0 + 4, o->f74.a);
                    func_020b8e58(&o->f74);
                    o->fa4 = 0;
                }
            } else {
                o->f6c.a[1] = 0x1000;
            }
        }
    }
    if (o->b7 == 1) {
        for (i = 0, e = o->arr; i < 4; i++, e++) {
            if (o->arr[i].a != 0) {
                func_020b8da8(e, data_027e1108, 1);
            }
        }
    }
}
}
