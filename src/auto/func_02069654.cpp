/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5cc0(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Node {
    s32 data;
    Node *next;
};

struct Sub {
    s32 x0;
    s32 x4;
    s32 x8;
    Fx32 xc;
};

struct Part {
    u8 pad[0x4];
    u32 flags;
    u8 pad2[0x48];
    Fx32 x50;
};

struct Obj {
    u8 pad[0x44];
    Part *parts[5];
    Part *x58;
    u8 pad2[0x298 - 0x5c];
    u8 list[0x300 - 0x298];
    Sub *x300;
};

extern "C" {
Node *func_0204561c(void *);
void func_020691e8(Obj *, s32);
}

extern "C" void func_02069654(Obj *self) {
    Node *n;
    s32 i;

    for (n = func_0204561c(self->list); n != 0; n = n->next) {
        func_020691e8(self, n->data);
    }
    Fx32 y = Fx32(0x58000) - Fx32(0x22000) * Fx32(0x2000);
    if (self->x300 != 0) {
        y += Fx32(func_020f5cc0(self->x300->xc.v >> 12, 0x22) << 12);
    }
    for (i = 0; i < 5; i++) {
        self->parts[i]->x50 = y + Fx32(i << 12) * Fx32(0x22000);
    }
    if (self->x300 != 0) {
        self->x58->flags |= 1;
        self->x58->x50 = Fx32(0x58000) + self->x300->xc;
    } else {
        self->x58->flags &= ~1;
    }
}
