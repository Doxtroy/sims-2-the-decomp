/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e434;
extern u8 *data_02139fa4;
extern u8 *data_0213d95c;
extern u8 data_02127a40[];

void func_02048108(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_020d59bc(s32 a);

static inline s32 hit(u16 x, u16 y, u8 *r) {
    u16 rh = *(u16 *) (r + 6);
    u16 rw = *(u16 *) (r + 4);
    u16 ry = *(u16 *) (r + 2);
    u16 rx = *(u16 *) (r + 0);
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

void func_020cd814(u8 *arg0) {
    s32 kind;
    u8 *q;
    u16 y;
    u16 x;

    kind = *(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x228);
    if (kind == 8) {
        func_02048108(data_02139fa4, 0x2e, 0, 0, 0, 0);
        func_02048108(data_02139fa4, 0x30, 1, 1, 0, 0);
        return;
    }
    if (kind == 7) {
        func_02048108(data_02139fa4, 0x2e, 0, 0, 0, 0);
        func_02048108(data_02139fa4, 0x30, 1, 2, 0, 0);
        return;
    }
    q = data_0213d95c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    x = *(u16 *) (q + 0x2a);
    y = *(u16 *) (q + 0x2c);
    if (hit(x, y, data_02127a40)) {
        *(s32 *) (*(u8 **) (arg0 + 0x44) + 4) &= ~1;
        *(s32 *) (*(u8 **) (arg0 + 0x48) + 4) |= 1;
        func_020d59bc(0x159);
        *(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x428) = 8;
        return;
    }
    if (hit(x, y, data_02127a40 + 8)) {
        *(s32 *) (*(u8 **) (arg0 + 0x50) + 4) &= ~1;
        *(s32 *) (*(u8 **) (arg0 + 0x54) + 4) |= 1;
        func_020d59bc(0x159);
        *(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x428) = 7;
    }
}
