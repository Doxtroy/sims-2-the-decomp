/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} Vec;

void func_01ffc270(s32 *out, const Vec *v) {
    s64 t = (s64) v->x * v->x;
    t += (s64) v->y * v->y;
    t += (s64) v->z * v->z;
    *(volatile u16 *) 0x040002B0 = 1;
    *(volatile u64 *) 0x040002B8 = (u64) (t << 2);
    while (*(volatile u16 *) 0x040002B0 & 0x8000) {
    }
    *out = (*(volatile s32 *) 0x040002B4 + 1) >> 1;
}
