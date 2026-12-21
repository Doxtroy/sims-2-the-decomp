/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Cam {
    s32 pos[3];
    s32 tgt[3];
    u8 pad[0x64 - 0x18];
    u8 dirty;
} Cam;
extern Cam data_02139fb4;

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

void func_020c0f38(u8 *o) {
    u8 F[0xb0];
    s32 s, bx, by, bz, x, y, z, px, py, pz, cx, cy, cz, x2, y2, z2;
    s32 flag, a, b, c;
    s32 r4, r3;

    s                   = *(s32 *) (o + 0x68);
    *(s32 *) (F + 0x90) = s;
    *(s32 *) (F + 0x20) = s;
    z                   = Mul(*(s32 *) (o + 0x84), s);
    *(s32 *) (F + 0x1c) = s;
    y                   = Mul(*(s32 *) (o + 0x80), s);
    *(s32 *) (F + 0x18) = s;
    x                   = Mul(*(s32 *) (o + 0x7c), s);
    bz                  = *(s32 *) (o + 0x78);
    *(s32 *) (F + 0x24) = bz;
    by                  = *(s32 *) (o + 0x74);
    *(s32 *) (F + 0x28) = by;
    bx                  = *(s32 *) (o + 0x70);
    *(s32 *) (F + 0x2c) = bx;
    *(s32 *) (F + 0x94) = x + bx;
    *(s32 *) (F + 0x98) = y + by;
    *(s32 *) (F + 0x9c) = z + bz;

    *(s32 *) (F + 0x38) = s;
    pz                  = Mul(*(s32 *) (o + 0x9c), s);
    *(s32 *) (F + 0x14) = pz;
    *(s32 *) (F + 0x34) = s;
    py                  = Mul(*(s32 *) (o + 0x98), s);
    *(s32 *) (F + 0x10) = py;
    *(s32 *) (F + 0x30) = s;
    px                  = Mul(*(s32 *) (o + 0x94), s);
    *(s32 *) (F + 0x0c) = px;
    *(s32 *) (F + 0x6c) = px;
    *(s32 *) (F + 0x70) = py;
    *(s32 *) (F + 0x74) = pz;
    cz                  = *(s32 *) (o + 0x90);
    z2                  = pz + cz;
    *(s32 *) (F + 0x3c) = cz;
    *(s32 *) (F + 0x08) = z2;
    cy                  = *(s32 *) (o + 0x8c);
    y2                  = py + cy;
    *(s32 *) (F + 0x40) = cy;
    *(s32 *) (F + 0x04) = y2;
    cx                  = *(s32 *) (o + 0x88);
    x2                  = px + cx;
    *(s32 *) (F + 0x44) = cx;
    *(s32 *) (F + 0x00) = x2;
    *(s32 *) (F + 0x48) = x2;
    *(s32 *) (F + 0xa0) = x2;
    *(s32 *) (F + 0x4c) = y2;
    *(s32 *) (F + 0xa4) = y2;
    *(s32 *) (F + 0x50) = z2;
    *(s32 *) (F + 0xa8) = z2;

    flag = 0;
    if (*(s32 *) (F + 0x94) != (*(s32 *) (F + 0x54) = data_02139fb4.pos[0]) ||
        *(s32 *) (F + 0x98) != (*(s32 *) (F + 0x58) = data_02139fb4.pos[1]) ||
        *(s32 *) (F + 0x9c) != (*(s32 *) (F + 0x5c) = data_02139fb4.pos[2])) {
        flag = 1;
    }
    if (flag) {
        a                    = *(s32 *) (F + 0x94);
        b                    = *(s32 *) (F + 0x98);
        c                    = *(s32 *) (F + 0x9c);
        *(s32 *) (F + 0x60)  = a;
        data_02139fb4.pos[0] = a;
        *(s32 *) (F + 0x64)  = b;
        data_02139fb4.pos[1] = b;
        *(s32 *) (F + 0x68)  = c;
        data_02139fb4.pos[2] = c;
        data_02139fb4.dirty  = 1;
    }

    r4 = 0;
    r3 = r4;
    if (*(s32 *) (F + 0xa0) == (*(s32 *) (F + 0x78) = data_02139fb4.tgt[0])) {
        if (*(s32 *) (F + 0xa4) == (*(s32 *) (F + 0x7c) = data_02139fb4.tgt[1])) {
            r3 = 1;
        }
    }
    if (r3) {
        if (*(s32 *) (F + 0xa8) == (*(s32 *) (F + 0x80) = data_02139fb4.tgt[2])) {
            r4 = 1;
        }
    }
    if (r4) {
        return;
    }
    a                    = *(s32 *) (F + 0xa0);
    b                    = *(s32 *) (F + 0xa4);
    c                    = *(s32 *) (F + 0xa8);
    *(s32 *) (F + 0x84)  = a;
    data_02139fb4.tgt[0] = a;
    *(s32 *) (F + 0x88)  = b;
    data_02139fb4.tgt[1] = b;
    *(s32 *) (F + 0x8c)  = c;
    data_02139fb4.tgt[2] = c;
    data_02139fb4.dirty  = 1;
}
