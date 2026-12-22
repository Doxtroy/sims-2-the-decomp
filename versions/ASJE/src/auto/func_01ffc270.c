/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec;

void func_01ffc270(s32 *out, const Vec *v) {
    s64 t = (s64) v->x * v->x;
    t += (s64) v->y * v->y;
    t += (s64) v->z * v->z;
    t <<= 2;

    *(volatile u16 *) 0x040002B0 = 1;
    *(u64 *) 0x040002B8          = t;

    while (*(volatile u16 *) 0x040002B0 & 0x8000) {
    }
    *out = ((s32) * (volatile u32 *) 0x040002B4 + 1) >> 1;
}
