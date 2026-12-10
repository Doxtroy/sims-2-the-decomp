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

struct Self {
    void *vt;
    u8 pad4[0x20];
    u8 m24[0x34];
    u8 m58[0x34];
    u8 m8c[0x34];
    u8 itemsA[0xc8];
    u8 itemsB[0xc8];
    u8 a250[0x74];
    u8 a2c4[8];
    s32 f2cc;
    s32 f2d0;
    Fx32 f2d4;
    Fx32 f2d8;
    s32 f2dc;
    s32 f2e0;
    s32 f2e4;
    s32 f2e8;
    s16 f2ec;
    u8 f2ee;
    u8 f2ef;
    u8 f2f0;
    u8 f2f1;
    u8 f2f2;
    u8 f2f3;
    u8 f2f4;
    u8 f2f5;
    u8 f2f6;
    u8 f2f7;
    u8 f2f8;
    u8 f2f9;
    u8 f2fa;
    u8 f2fb;
    u8 pad2fc[0x3c];
    u8 a338[0x14];
    s32 f34c;
    u8 a350[0x10];
    s32 f360[9];
    u8 a384[0x20];
    s32 f3a4;
    s32 f3a8;
    s32 f3ac;
    u8 pad3b0[0x2a];
    s16 f3da;
    s16 f3dc;
    s16 f3de;
    Fx32 f3e0;
    Fx32 f3e4;
};

extern "C" {
void func_02046b24(void *, s32, s32, s32, s32);
void func_02045a3c(void *);
void func_02046384(void *, s32, s32);
extern u8 data_0212f98c[];
extern Self *data_02139250;

Self *func_0200a724(Self *self, s32 arg1, s8 arg2, s32 arg3) {
    u8 *p;
    u8 *q;

    func_02046b24(self, 0x1E, arg1, arg2, arg3);
    self->vt = data_0212f98c;
    func_02045a3c(self->m24);
    func_02045a3c(self->m58);
    func_02045a3c(self->m8c);
    p = self->itemsA;
    q = self->itemsB;
    do {
        *(s32 *) (p + 8)   = 0;
        *(s32 *) (p + 0xC) = 0;
        p += 0x14;
    } while (p != q);
    do {
        *(s32 *) (q + 8)   = 0;
        *(s32 *) (q + 0xC) = 0;
        q += 0x14;
    } while (q != self->a250);
    func_02046384(self->itemsA, 0, 0xC8);
    func_02046384(self->itemsB, 0, 0xC8);
    func_02046384(self->a250, 0, 0x74);
    func_02046384(self->a2c4, 0, 5);
    func_02046384(self->a338, 0, 0x14);
    self->f3da = 0;
    self->f3dc = 0;
    self->f3de = -1;
    self->f3e0 = Fx32(0);
    self->f3e4 = Fx32(0);
    self->f34c = 0;
    self->f2cc = 0;
    self->f2d0 = 0;
    self->f2d4 = Fx32(0);
    self->f2d8 = Fx32(0);
    self->f2dc = 0;
    self->f2e0 = 0;
    self->f2e4 = 0;
    self->f2e8 = 0;
    self->f2ec = 0;
    self->f2ee = 0;
    self->f2ef = 0;
    self->f2f0 = 0;
    self->f2f1 = 0;
    self->f2f2 = 0;
    self->f2f3 = 0;
    self->f2f4 = 0;
    self->f2f5 = 0;
    self->f2f6 = 0;
    self->f2f7 = 0;
    self->f2f8 = 0;
    self->f2f9 = 0;
    self->f2fa = 0;
    self->f2fb = 0;
    func_02046384(self->a350, 0, 0x10);
    self->f360[0] = 0;
    self->f360[1] = 0;
    self->f360[2] = 0;
    self->f360[3] = 0;
    self->f360[4] = 0;
    self->f360[5] = 0;
    self->f360[6] = 0;
    self->f360[7] = 0;
    self->f360[8] = 0;
    func_02046384(self->a384, 0, 0x20);
    self->f3a4    = 0;
    self->f3a8    = 0;
    self->f3ac    = 0;
    data_02139250 = self;
    if (arg1 == 1) {
        self->f2f4 = arg2;
        self->f2f3 = 1;
        self->f2f2 = 2;
    } else {
        if (arg1 == 2) {
            self->f2f2 = 1;
        } else {
            self->f2f2 = 0;
        }
        self->f2f4 = 0;
    }
    self->f2f3 = 1;
    return self;
}
}
