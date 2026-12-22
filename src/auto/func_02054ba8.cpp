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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 16;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

typedef struct {
    u8 p[0x24];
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
    u16 f0, f2, f4;
    u16 f6;
} Pad;
typedef struct {
    u8 p[0x50];
    u8 f50;
} Glob;

extern "C" {
extern s16 data_0212b360[];
extern Fx32 data_0213e40c;
extern u32 data_0213e410;
extern Fx32 data_027e1104;
extern Cam data_0213a278;
extern Pad *data_02139e8c;
extern Glob *data_0213e434;
extern void *data_02139fa4;
void func_02054a4c(Obj *, s32);
void func_020488d8(Cam *, Fx32, s32);
void func_02048988(Cam *, Fx32, Fx32);
void func_02048470(Cam *);
void func_02048108(void *, s32, s32, s32, s32, s32);
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212b360[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212b360[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

/* Scrolling text screen: moves the background and draws a new line every 16 pixels */
extern "C" void func_02054ba8(Obj *o) {
    Fx32 pos = o->pos + o->speed;
    s32 line = pos.Int();
    s32 done;

    /* function static: Fx32 angle = data_027e1104 (value, then its guard flag) */
    if (!(data_0213e410 & 1)) {
        data_0213e40c.v = data_027e1104.v;
        data_0213e410 |= 1;
    }
    if (line != o->line) {
        if (o->speed < Fx32(0)) {
            func_02054a4c(o, line + 0x10);
        } else {
            func_02054a4c(o, line);
        }
    }
    o->pos  = pos;
    o->line = line;
    func_020488d8(&data_0213a278, data_0213e40c, 0);
    func_02048988(&data_0213a278, Fx32(0x80000) + Cos(data_0213e40c) * Fx32(0) + Sin(data_0213e40c) * Fx32(0),
                  o->pos + Fx32(0x70000) + Cos(data_0213e40c) * Fx32(0) - Sin(data_0213e40c) * Fx32(0));
    func_02048470(&data_0213a278);
    done = 0;
    if (o->line == 0x1b3) {
        done = 1;
    }
    if (o->line >= 0x8e) {
        u16 k = data_02139e8c->f6;
        if ((k & 8) || (k & 4) || (k & 2) || (k & 1)) {
            done = 1;
        }
    }
    if (done == 0) {
        return;
    }
    func_02048108(data_02139fa4, 2, 0, 0, data_0213e434->f50, 1);
    func_02048108(data_02139fa4, 12, 1, 4, 0, 0);
}
