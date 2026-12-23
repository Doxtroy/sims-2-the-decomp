/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 Add(const Fx32 &b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    s32 Int() const {
        return v >> 16;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

typedef struct {
    u8 p[0xc];
    Fx32 pos;
    Fx32 speed;
    s32 line;
} Obj;
typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;
typedef struct {
    u8 b0 : 2;
    u8 held : 1;
    u8 b3 : 5;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
} Touch;

extern "C" {
extern s16 data_0212ae60[];
extern Fx32 data_0213df40;
extern u32 data_0213df3c;
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
extern Fx32 data_027e1114;
extern Fx32 data_027e1118;
extern Fx32 data_027e1130;
extern Cam data_02139d58;
extern Touch *data_0213d43c;
void func_02055bd8(Obj *, s32);
s32 func_020f5938(s32);
s32 func_020f5c04(s32, s32);
void func_020488ec(Cam *, Fx32, s32);
void func_02048930(Cam *, Fx32, s32);
void func_0204899c(Cam *, Fx32, Fx32);
void func_02048484(Cam *);
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212ae60[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212ae60[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline Fx32 Sqrt(Fx32 a) {
    return Fx32(func_020f5938(a.v));
}
static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f5c04(y.v, x.v));
}
static inline Fx32 Wrap(Fx32 a) {
    while (a.v < data_027e1104.v) {
        a.v += data_027e110c.v;
    }
    while (a.v > data_027e110c.v) {
        a.v -= data_027e110c.v;
    }
    return a;
}

/* Scrolling text screen that the stylus can rotate and zoom */
extern "C" void func_02055cec(Obj *o) {
    Fx32 pos = o->pos + o->speed;
    u32 line = pos.Int();

    /* function static: Fx32 angle = data_027e1104 (value, then its guard flag) */
    if (!(data_0213df3c & 1)) {
        data_0213df40.v = data_027e1104.v;
        data_0213df3c |= 1;
    }
    if (line != o->line) {
        if (o->speed < Fx32(0)) {
            func_02055bd8(o, line + 0x10);
        } else {
            func_02055bd8(o, line);
        }
    }
    if (data_0213d43c->held) {
        s32 x = data_0213d43c->x;
        s32 y = data_0213d43c->y;
        if (x > 0x31 && x < 0xf7 && y >= 0x22 && y <= 0xb8) {
            s32 dx        = x - 0x94;
            s32 dy        = y - 0x6d;
            Fx32 len      = Sqrt(Fx32((dy * dy + dx * dx) << 12));
            Fx32 dist     = len / Fx32(0x4b000);
            data_0213df40 = Wrap(Atan2(Fx32(dy << 12), Fx32(dx << 12)).Add(data_027e1114));
            if (dist > Fx32(0x1000)) {
                dist = Fx32(0x1000);
            }
            func_02048930(&data_02139d58, dist * Fx32(data_027e1130.v * -2).Add(data_027e1118), 0);
        }
    }
    o->pos  = pos;
    o->line = line;
    func_020488ec(&data_02139d58, data_0213df40, 0);
    func_0204899c(&data_02139d58, Fx32(0x80000) + Cos(data_0213df40) * Fx32(-0x14000) + Sin(data_0213df40) * Fx32(-0xc000),
                  o->pos + Fx32(0x53000) + Cos(data_0213df40) * Fx32(-0xc000) - Sin(data_0213df40) * Fx32(-0x14000));
    func_02048484(&data_02139d58);
}
