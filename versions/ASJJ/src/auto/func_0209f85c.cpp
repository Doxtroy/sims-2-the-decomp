/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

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

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    u16 x;
    u16 y;
};

struct Obj {
    u8 pad[0x24];
    u8 f24;
    u8 f25;
    u8 pad26[2];
    void *f28;
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    void *f30;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 pad37;
    Spr *s38;
    Spr *s3c;
    Spr *s40;
    Spr *s44;
    Spr *s48;
    u8 f4c;
    u8 f4d;
    u8 f4e;
    u8 pad4f;
    s16 f50;
    u8 f52;
    u8 pad53;
    u16 f54;
    u16 f56;
    u8 f58;
    u8 pad59;
    s16 f5a;
    u8 f5c;
    u8 f5d;
    u8 f5e;
    u8 f5f;
    u8 f60;
    u8 f61;
};

extern "C" {
extern u16 data_02124780;
extern u16 data_02124790;
extern u16 data_02124788;
extern u16 data_02124784;
extern u16 data_0212477c;
extern C16 data_0212478c;
extern Touch *data_0213d43c;
extern s32 data_0213996c;
extern s32 data_02139a84;

s32 func_020f59a4(s32, s32);
void func_020d54a8(s32);
void func_02016680(Spr *, u16, s32);
void func_0209f400(Obj *, s32, s32);
void func_0203d23c(s32, C16);
void func_0203cc3c(s32, s32);
void func_0203ded0(C16, u16, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_0203c624(s32, s32, s32, s32, s32, s32, s32);
void func_02051b54(s32, s32, s32);
void func_02051dbc(C16);
void func_02051b30(s32);
s32 func_020524a8(s32);
void func_0205161c(s32, s32, s32, s32, s32, s32);
void func_0203c368(s32, s32);
void func_0203c2f8(s32, s32);
void func_020451e0(s32);
void func_0204811c(s32, s32, s32, s32, s32, s32);
void func_0209f6b8(Obj *);
void func_0209f510(Obj *);
void func_0203ce08(s32);
}

static inline Fx32 FxDiv(const Fx32 &a, Fx32 b) {
    return Fx32(func_020f59a4(a.v, b.v));
}

static inline Fx32 FxMul(const Fx32 &a, Fx32 b) {
    return Fx32((s32) (((s64) a.v * b.v + 0x800) >> 12));
}

static inline void Show(const C16 &c) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    func_0203ded0(c, 0xf7a, 1, 0, 0, 0, 0x10, p, q, 3);
}

static inline void Open(Obj *o, s32 id) {
    if (o->f4d == 0) {
        C16 c = data_0212478c;
        func_0203d23c(0, c);
        func_0203cc3c(0, 0);
        Show(c);
        func_0203c624(0, 1, 0, 0, 0, 0x12, 0x12);
        func_02051b54(3, 0, -1);
        func_02051dbc(c);
        func_02051b30(0xc);
        func_0205161c(10, 8, 8, 0x80, func_020524a8(id), 0);
        func_0203c368(0, -0x380000);
        func_0203c2f8(0, -0x200000);
    }
    o->f4c = 1;
    o->f4e = 1;
    o->f4d = 1;
}

extern "C" void func_0209f85c(Obj *o) {
    Spr *s;
    s32 sx;
    s32 sy;

    switch (o->f58) {
        case 1:
            o->f58 = 2;
            break;
        case 3:
            o->f58 = 0;
            if (o->f61 != 0) {
                func_020d54a8(0x170);
                func_02016680(o->s38, data_02124780, 0);
                o->f36 = 3;
            } else {
                func_020d54a8(0x171);
                func_02016680(o->s38, data_02124790, 0);
                o->f36 = 4;
            }
            break;
    }
    if (o->f5c != 0 && o->f2c == 0) {
        if (o->f2d != 1 && o->f2d != 2) {
            func_0209f400(o, 0, 1);
        } else {
            func_0209f400(o, 0, 2);
        }
    }
    if (o->f5e != 0 && o->f34 == 0) {
        if (o->f35 != 1 && o->f35 != 2) {
            func_0209f400(o, 1, 1);
        } else {
            func_0209f400(o, 1, 2);
        }
    }
    if (o->f5d != 0) {
        s = o->s38;
        if (s->f4 & 0x400000) {
            if (o->f36 != 1 && o->f36 != 2) {
                func_02016680(s, data_02124788, 0);
                o->f36 = 1;
            } else {
                func_02016680(s, data_02124784, 0);
                o->f36 = 2;
            }
        }
    } else if (o->f36 != 3 && o->f36 != 4) {
        func_02016680(o->s38, data_0212477c, 0);
        o->f36 = 0;
    }
    o->f5f = 0;
    o->f60 = 0;
    if (data_0213d43c->b4 && o->f4c != 0 && o->f4d == 0) {
        o->f54 = data_0213d43c->x;
        o->f56 = data_0213d43c->y;
        if (o->f54 > 0x5d && o->f54 < 0xa2 && o->f56 > 0xc && o->f56 < 0x39) {
            Open(o, 0x683);
        } else if (o->f54 > 0x5d && o->f54 < 0xa2 && o->f56 > 0x86 && o->f56 < 0xb3) {
            Open(o, 0x685);
        } else {
            sx = o->s38->x.v >> 12;
            if (o->f54 > sx - 0x30 && o->f54 < sx + 0x30 && o->f56 > (sy = o->s38->y.v >> 12) - 0x1c && o->f56 < sy + 0x1c) {
                Open(o, 0x684);
            } else if (o->f54 > 0x10 && o->f54 < 0x30 && o->f56 > 0x10 && o->f56 < 0x30) {
                o->s48->f4 &= ~1;
                o->s44->f4 |= 1;
                func_020451e0(data_0213996c);
                o->f4c = 0;
            }
        }
    } else if (data_0213d43c->b4 && o->f4c == 0) {
        o->f54 = data_0213d43c->x;
        o->f56 = data_0213d43c->y;
        if (o->f54 > 0xd0 && o->f54 < 0xf0 && o->f56 > 0x10 && o->f56 < 0x30) {
            func_020d54a8(0x171);
            o->s3c->f4 &= ~1;
            o->s40->f4 |= 1;
            func_020451e0(data_0213996c);
            func_0204811c(data_02139a84, 0xc, 1, 0, 0, 0);
            return;
        }
        if (o->f54 > 0x5d && o->f54 < 0xa2 && o->f56 > 0xc && o->f56 < 0x39) {
            if (o->f5c != 0) {
                func_0209f400(o, 0, 3);
                o->f5f = 1;
                func_020d54a8(0x170);
            } else {
                func_020d54a8(0x171);
                func_0209f400(o, 0, 4);
            }
        } else if (o->f54 > 0x5d && o->f54 < 0xa2 && o->f56 > 0x86 && o->f56 < 0xb3) {
            if (o->f5e != 0) {
                func_0209f400(o, 1, 3);
                o->f60 = 1;
                func_020d54a8(0x170);
            } else {
                func_020d54a8(0x171);
                func_0209f400(o, 1, 4);
            }
        } else {
            sx = o->s38->x.v >> 12;
            if (o->f54 > sx - 0x30 && o->f54 < sx + 0x30 && o->f56 > (sy = o->s38->y.v >> 12) - 0x1c && o->f56 < sy + 0x1c) {
                o->f50 = sx - o->f54;
                o->f52 = 1;
                o->f58 = 1;
            } else if (o->f54 > 0x10 && o->f54 < 0x30 && o->f56 > 0x10 && o->f56 < 0x30) {
                o->s44->f4 &= ~1;
                o->s48->f4 |= 1;
                func_020451e0(data_0213996c);
                o->f4c = 1;
            }
        }
    } else if (data_0213d43c->b2 && o->f4c == 0) {
        o->f54 = data_0213d43c->x;
        o->f56 = data_0213d43c->y;
        if (o->f52 != 0) {
            if (o->f54 + o->f50 < 0x2f) {
                o->f54 = 0x2f - o->f50;
            }
            if (o->f54 + o->f50 > 0xcf) {
                o->f54 = 0xcf - o->f50;
            }
            o->s38->x = Fx32((o->f50 + o->f54) << 12);
            o->f5a    = o->s38->x.v >> 12;
            o->f5a -= 0x2f;
            o->f5a = (FxMul(FxDiv(Fx32(o->f5a << 12), Fx32(0xa0000)), Fx32(0xb4000)).v >> 12) - 0x5a;
        }
    } else if (data_0213d43c->b5 && o->f4c == 0 && o->f52 != 0) {
        o->f61    = 0;
        o->f52    = 0;
        o->f58    = 3;
        o->s38->x = Fx32(0x80000);
    }
    s = o->s38;
    if (s->f4 & 0x400000) {
        switch (o->f36) {
            case 1:
            case 2:
                if (o->f5c == 0) {
                    func_02016680(s, data_0212477c, 0);
                    o->f36 = 0;
                }
                break;
            case 3:
            case 4:
                func_02016680(s, data_0212477c, 0);
                o->f36 = 0;
                break;
        }
    }
    func_0209f6b8(o);
    func_0209f510(o);
    if (data_0213d43c->b4 && o->f4d != 0 && o->f4c != 0 && o->f4e == 0) {
        func_0203ce08(0);
        o->f4c = 0;
        o->f4d = 0;
        o->s48->f4 &= ~1;
        o->s44->f4 |= 1;
    }
    if (o->f4e != 0) {
        o->f4e = 0;
    }
}
