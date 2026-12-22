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

extern "C" s32 func_020f59a4(s32, s32);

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
        return Fx32(func_020f59a4(v, b.v));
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
extern C16 data_ov009_0214bb6c;
extern C16 data_ov009_0214bb70;
extern C16 data_ov009_0214bb74;
extern C16 data_ov009_0214bb78;
extern C16 data_ov009_0214bb7c;
extern u8 data_ov009_0214bb80[];
extern void *data_027e20cc;
extern Fx32 data_027e112c;
extern Cam data_02139d58;
extern u8 data_027e00fc[];
void func_01ffe28c(void);

void func_0205020c(s32);
void func_0203cfe4(s32);
void func_0203cef8(s32);
void func_0203d23c(s32, C16);
void func_0203e270(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_0203f220(void *, s32, s32);
void func_0203ca28(s32, s32, s32);
void func_0203c7e4(s32, s32, s32, s32, s32, s32);
Spr *func_020468a0(s32, s32, s32);
Spr *func_020170bc(Spr *, s32);
void func_ov009_0214b484(Obj *, Spr *);
void func_02048930(Cam *, W, s32);
void func_02048974(Cam *, W);
void func_0204837c(Cam *, void (*)(void));
void func_02050718(s32, s32, s32, s32, s32);
void func_02051b54(s32, s32, s32);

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
    func_0203e270(bg, id, 0, 0, 0, 0x100, p, q, 0);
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

void func_ov009_0214b5fc(Obj *o) {
    Spr *s;
    s32 i;

    func_0205020c(1);
    func_0203cfe4(1);
    func_0203cef8(0xb000);
    *(u32 *) (0x4000000 + (data_027e0000 << 12)) |= 0x800000;
    func_0203d23c(3, data_ov009_0214bb6c);
    Show3(3, 0x9db);
    func_0203d23c(0, data_ov009_0214bb70);
    Show3(0, 0x13a5);
    func_0203d23c(1, data_ov009_0214bb74);
    Show3(1, 0x13a7);
    func_0203d23c(1, data_ov009_0214bb7c);
    Show3(1, 0x13a6);
    func_0203d23c(2, data_ov009_0214bb78);
    func_0203f220(data_ov009_0214bb80, 0xf0, 1);
    func_0203ca28(2, 0x1c2, 0xf0);
    func_0203c7e4(2, 0, 0, 0x20, 0x20, 0x1c2);
    *(u16 *) 0x4001048 = 0x3d;
    *(u16 *) 0x400104a = 0x3f0b;
    *(u32 *) 0x4001000 |= 0x2000;
    *(u16 *) 0x4001050 = 0x1844;
    *(u16 *) 0x4001052 = 0x808;
    o->f5c             = 0;
    s                  = func_020468a0(0x74, 0, 4);
    if (s != 0) {
        s = func_020170bc(s, 0);
    }
    func_ov009_0214b484(o, s);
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
    data_02139d58.f28 = data_027e00fc;
    data_02139d58.f2c = (u8 *) 0x4000030 + (data_027e0000 << 12);
    func_02048930(&data_02139d58, W(0), 0);
    func_02048974(&data_02139d58, W(0x60000));
    func_0204837c(&data_02139d58, func_01ffe28c);
    func_02050718(1, 4, 6, 5, 1);
    func_02051b54(2, 0, 0);
    for (i = 0; i < 4; i++) {
        o->f4c[i] = 0;
    }
    o->f12 = 0;
}
}
