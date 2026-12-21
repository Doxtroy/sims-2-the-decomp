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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
};

struct Mtx43 {
    Fx32 _00, _01, _02;
    Fx32 _10, _11, _12;
    Fx32 _20, _21, _22;
    Fx32 _30, _31, _32;
};

struct Mtx44;

extern "C" {
void func_020f5808(const Mtx44 *src, Mtx43 *dst);

void func_01ffb98c(Vec3 *out, const Mtx44 *m, const Vec3 *v) {
    Mtx43 t;
    out->x.v = 0;
    out->y.v = 0;
    out->z.v = 0;
    func_020f5808(m, &t);
    s32 x    = v->x.v;
    s32 y    = v->y.v;
    s32 z    = v->z.v;
    out->x.v = (s32) (((s64) x * t._00.v + (s64) y * t._10.v + (s64) z * t._20.v) >> 12);
    out->x += Fx32(t._30);
    out->y.v = (s32) (((s64) x * t._01.v + (s64) y * t._11.v + (s64) z * t._21.v) >> 12);
    out->y += Fx32(t._31);
    out->z.v = (s32) (((s64) x * t._02.v + (s64) y * t._12.v + (s64) z * t._22.v) >> 12);
    out->z += Fx32(t._32);
}
}
