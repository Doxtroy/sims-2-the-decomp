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
extern s16 data_0212ae60[];
extern Fx32 data_0213df34;
extern u32 data_0213df38;
extern Fx32 data_027e1104;
extern Cam data_02139d58;
extern Pad *data_0213996c;
extern Glob *data_0213df5c;
extern void *data_02139a84;
void func_02054c5c(Obj *, s32);
void func_020488ec(Cam *, Fx32, s32);
void func_0204899c(Cam *, Fx32, Fx32);
void func_02048484(Cam *);
void func_0204811c(void *, s32, s32, s32, s32, s32);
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

/* Scrolling text screen: moves the background and draws a new line every 16 pixels */
extern "C" void func_02054db8(Obj *o) {
    Fx32 pos = o->pos + o->speed;
    s32 line = pos.Int();
    s32 done;

    /* function static: Fx32 angle = data_027e1104 (value, then its guard flag) */
    if (!(data_0213df38 & 1)) {
        data_0213df34.v = data_027e1104.v;
        data_0213df38 |= 1;
    }
    if (line != o->line) {
        if (o->speed < Fx32(0)) {
            func_02054c5c(o, line + 0x10);
        } else {
            func_02054c5c(o, line);
        }
    }
    o->pos  = pos;
    o->line = line;
    func_020488ec(&data_02139d58, data_0213df34, 0);
    func_0204899c(&data_02139d58, Fx32(0x80000) + Cos(data_0213df34) * Fx32(0) + Sin(data_0213df34) * Fx32(0),
                  o->pos + Fx32(0x70000) + Cos(data_0213df34) * Fx32(0) - Sin(data_0213df34) * Fx32(0));
    func_02048484(&data_02139d58);
    done = 0;
    if (o->line == 0x1b3) {
        done = 1;
    }
    if (o->line >= 0x8e) {
        u16 k = data_0213996c->f6;
        if ((k & 8) || (k & 4) || (k & 2) || (k & 1)) {
            done = 1;
        }
    }
    if (done == 0) {
        return;
    }
    func_0204811c(data_02139a84, 2, 0, 0, data_0213df5c->f50, 1);
    func_0204811c(data_02139a84, 12, 1, 4, 0, 0);
}
