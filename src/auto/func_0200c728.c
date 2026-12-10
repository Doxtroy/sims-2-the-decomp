/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[4];
    s32 x;
    s32 y;
    s32 z;
    u8 pad10[3];
    s8 type;
} Shape;

void func_01ffc2ec(s32 *out, volatile s32 *v, s32 c, s32 d);
void func_0200ccd8(s32 *out, Shape *a, Shape *b);
void func_0200cbc8(s32 *out, Shape *a, Shape *b);
void func_0200c9f4(s32 *out, Shape *a, Shape *b);
void func_0200c90c(s32 *out, Shape *a, Shape *b);

void func_0200c728(s32 *out, Shape *a, Shape *b) {
    volatile s32 st[6];
    s32 ax;
    s32 ay;
    s32 az;
    s32 dx;
    s32 dy;
    s32 dz;

    switch (a->type * 6 + b->type) {
        case 0:
            az    = a->z;
            st[2] = az;
            dz    = b->z - az;
            ay    = a->y;
            st[1] = ay;
            dy    = b->y - ay;
            ax    = a->x;
            st[0] = ax;
            dx    = b->x - ax;
            st[3] = dx;
            st[4] = dy;
            st[5] = dz;
            func_01ffc2ec(out, &st[3], dx, ax);
            return;
        case 5:
            func_0200ccd8(out, a, b);
            return;
        case 3:
            func_0200cbc8(out, a, b);
            return;
        case 30:
            func_0200ccd8(out, b, a);
            return;
        case 35:
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
        case 33:
            func_0200c9f4(out, a, b);
            return;
        case 18:
            func_0200cbc8(out, b, a);
            return;
        case 23:
            func_0200c9f4(out, b, a);
            return;
        case 21:
            func_0200c90c(out, a, b);
            return;
        case 4:
        case 22:
        case 24:
        case 27:
        case 28:
        case 29:
        case 34:
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
        default:
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
    }
}
