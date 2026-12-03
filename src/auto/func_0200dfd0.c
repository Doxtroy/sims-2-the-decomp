/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 a, b, c, d;
} B4;
extern B4 data_0212fbb8;

typedef struct {
    u16 h[12];
    u8 pad18[4];
    u8 c[4];
    u8 f20;
} Obj;

static inline u8 GetB(s32 arg0) {
    B4 t = data_0212fbb8;
    return ((u8 *) &t)[arg0];
}

void func_0200dfd0(s32 arg0, Obj *o) {
    o->c[0]  = GetB(0);
    o->c[1]  = GetB(1);
    o->c[2]  = GetB(2) + 1;
    o->c[3]  = GetB(3);
    o->h[0]  = 0xffff;
    o->h[1]  = 0xffff;
    o->h[2]  = 0xffff;
    o->h[3]  = 0xffff;
    o->h[4]  = 0xffff;
    o->h[5]  = 0xffff;
    o->h[6]  = 0xffff;
    o->h[7]  = 0xffff;
    o->h[8]  = 0xffff;
    o->h[9]  = 0;
    o->h[10] = 0xffff;
    o->h[11] = 0;
    o->f20   = 0;
    if (arg0 == 0x39) {
        o->h[0] = 0xc0d;
        o->h[1] = 0xcfc;
        o->h[2] = 0xc20;
        o->h[3] = 8;
        o->h[4] = 10;
        o->h[5] = 0x19;
        o->h[7] = 9;
        return;
    }
    o->h[0] = 0x1295;
    o->h[1] = 0x137c;
    o->h[2] = 0x12aa;
    o->h[3] = 1;
    o->h[4] = 10;
    o->h[5] = 0x19;
    o->h[7] = 9;
}
