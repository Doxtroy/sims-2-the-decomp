/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;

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
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Obj {
    u8 pad[4];
    u16 x4, x6;
    u8 flags;
    u8 f9;
    s8 fa;
    u8 pad_b;
    Fx32 target;
    Fx32 disp;
    u8 pad14[6];
    s16 timer;
    u8 f1c;
};

static inline A16 MakeA16(u16 x, u16 y) {
    A16 r;
    r.a = x;
    r.b = y;
    return r;
}

/* moves the displayed value toward the target by 2.0 per frame */
static inline void Approach(Obj *p) {
    if (p->disp < p->target) {
        p->disp += Fx32(0x2000);
        if (p->disp > p->target) {
            p->disp = p->target;
        }
        p->flags |= 1;
    } else if (p->disp > p->target) {
        p->disp -= Fx32(0x2000);
        if (p->disp < p->target) {
            p->disp = p->target;
        }
        p->flags |= 1;
    }
}

extern "C" {
extern S16 data_0211f4f4;
extern u8 *data_0213df5c;
extern s8 data_0211f4f8[];
void func_02051dbc(S16);
void func_02051b54(s32, s32, s32);
void func_0203e270(s32, u16, u16, s32, s32, s32, A16, B8, s32);
void func_0204d104(void *, u8 *, s32);
void func_0205134c(s32, s32, s32, u8 *, s32);
void func_02050970(s32);
u8 *func_020524a8(s32);
void func_02072520(Obj *);
void func_0203c5c0(s32, s32, s32, s32);

static inline void Label(Obj *p) {
    B8 b;

    b.a = 0;
    b.b = 0x16;
    b.c = 0x12;
    b.d = 2;
    func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(0, p->f9), b, 0x105);
}

void func_02072050(Obj *p) {
    u8 buf[44];

    func_02051dbc(data_0211f4f4);
    func_02051b54(0, 4, -1);
    p->fa = 0;
    Label(p);
    func_0204d104(data_0213df5c + 0x47f8, buf, 0x1e);
    func_0205134c(0x31, 0x3c, 0xb4, buf, 2);
    func_02050970(*(s32 *) (data_0213df5c + 0x2f68));
    func_0205134c(0x41, 0x66, 0xb4, func_020524a8(0x1c), 2);
    func_0205134c(0x4d, 0x8e, 0xb4, func_020524a8(0x975), 2);
    p->fa = data_0211f4f8[*(s32 *) (data_0213df5c + 0x2174)];
    Approach(p);
    if (p->flags & 1) {
        func_02072520(p);
        p->flags &= ~1;
    }
    if (p->timer-- > 0) {
        return;
    }
    if (p->f1c == 0) {
        return;
    }
    func_0203c5c0(1, -0x380000, 0x400000, 0x3c);
    p->f1c = 0;
}
}
