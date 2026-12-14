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

extern "C" s32 func_020f5eb8(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
};

struct W {
    s32 v;
    W() {}
    W(s32 x) :
        v(x) {}
};

struct Spr {
    u8 pad[0x14];
    u32 f14;
    u8 pad2[0x50 - 0x18];
    Fx32 x;
    Fx32 y;
};

struct Obj {
    Fx32 f0;
    Fx32 f4;
    Fx32 f8;
    Fx32 fc;
    u8 pad10[2];
    u8 f12;
    u8 pad13;
    Fx32 f14;
    s32 f18;
    u8 pad1c[0x2c - 0x1c];
    Spr *s2c;
    u8 pad30[0x3c - 0x30];
    Spr *s3c;
    u8 pad40[0x4c - 0x40];
    s32 f4c[4];
    s32 f5c;
};

typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;

extern "C" {
extern s32 data_027e0000;
extern C16 data_ov009_0214c04c;
extern C16 data_ov009_0214c050;
extern C16 data_ov009_0214c054;
extern C16 data_ov009_0214c058;
extern C16 data_ov009_0214c05c;
extern u8 data_ov009_0214c060[];
extern void *data_027e20cc;
extern Fx32 data_027e112c;
extern Cam data_0213a278;
extern u8 data_027e00fc[];
void func_01ffe28c(void);

void func_02050270(s32);
void func_0203cfb0(s32);
void func_0203cec4(s32);
void func_0203d208(s32, C16);
void func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_0203f1b8(void *, s32, s32);
void func_0203c9f4(s32, s32, s32);
void func_0203c7b0(s32, s32, s32, s32, s32, s32);
Spr *func_0204688c(s32, s32, s32);
Spr *func_020170c4(Spr *, s32);
void func_ov009_0214b964(Obj *, Spr *);
void func_0204891c(Cam *, W, s32);
void func_02048960(Cam *, W);
void func_02048368(Cam *, void (*)(void));
void func_0205077c(s32, s32, s32, s32, s32);
void func_02051a50(s32, s32, s32);

static inline void Show(s32 bg, s32 id) {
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
    func_0203e23c(bg, id, 0, 0, 0, 0x100, p, q, 0);
}

static inline void Show2(s32 bg, s32 id) {
    Show(bg, id);
}

static inline void Show3(s32 bg, s32 id) {
    Show2(bg, id);
}

static inline void SetPos(Spr **s) {
    (*s)->x = Fx32(0x45000);
    (*s)->y = Fx32(0x4e000);
}

void func_ov009_0214badc(Obj *o) {
    Spr *s;
    s32 i;

    func_02050270(1);
    func_0203cfb0(1);
    func_0203cec4(0xb000);
    *(u32 *) (0x4000000 + (data_027e0000 << 12)) |= 0x800000;
    func_0203d208(3, data_ov009_0214c04c);
    Show3(3, 0x9db);
    func_0203d208(0, data_ov009_0214c050);
    Show3(0, 0x13a5);
    func_0203d208(1, data_ov009_0214c054);
    Show3(1, 0x13a7);
    func_0203d208(1, data_ov009_0214c05c);
    Show3(1, 0x13a6);
    func_0203d208(2, data_ov009_0214c058);
    func_0203f1b8(data_ov009_0214c060, 0xf0, 1);
    func_0203c9f4(2, 0x1c2, 0xf0);
    func_0203c7b0(2, 0, 0, 0x20, 0x20, 0x1c2);
    *(u16 *) 0x4001048 = 0x3d;
    *(u16 *) 0x400104a = 0x3f0b;
    *(u32 *) 0x4001000 |= 0x2000;
    *(u16 *) 0x4001050 = 0x1844;
    *(u16 *) 0x4001052 = 0x808;
    o->f5c             = 0;
    s                  = func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    func_ov009_0214b964(o, s);
    s->f14 = (s->f14 & ~0xc00) | 0x400;
    SetPos(&o->s2c);
    SetPos(&o->s3c);
    data_027e20cc     = (u8 *) 0x4000030 + (data_027e0000 << 12);
    o->f14            = Fx32(0);
    o->f18            = 0;
    o->f8             = Fx32(0);
    o->f0             = Fx32(0);
    o->f4             = Fx32(0);
    o->fc             = data_027e112c / Fx32(0x5000) / Fx32(0x14000);
    data_0213a278.f28 = data_027e00fc;
    data_0213a278.f2c = (u8 *) 0x4000030 + (data_027e0000 << 12);
    func_0204891c(&data_0213a278, W(0), 0);
    func_02048960(&data_0213a278, W(0x60000));
    func_02048368(&data_0213a278, func_01ffe28c);
    func_0205077c(1, 4, 6, 5, 1);
    func_02051a50(2, 0, 0);
    for (i = 0; i < 4; i++) {
        o->f4c[i] = 0;
    }
    o->f12 = 0;
}
}
