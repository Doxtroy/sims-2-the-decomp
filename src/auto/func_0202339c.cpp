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
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

extern "C" {

M2C_UNK func_020276c8(void *);
M2C_UNK func_020379ac(void *);
M2C_UNK func_0201d124(void *);
M2C_UNK func_02019cdc(void *);
M2C_UNK func_0201d56c(void *);
M2C_UNK func_0201d844(void *);
M2C_UNK func_01ffac40(void *, void *);
M2C_UNK func_020117e8(s32, s32, void *, void *);
M2C_UNK func_02018acc(void *);
void func_02010f18(void *, Vec3 *, s32);

extern u8 *data_0213e580;

void func_0202339c(u8 *arg0) {
    u8 m1[0x1C];
    u8 m2[0x1C];
    u8 m3[0x3C];
    u8 m4[0x30];
    u8 m5[0x24];
    u8 m6[0x18];
    Vec3 v;

    func_020276c8(m1);
    *(s32 *) (m1 + 0x18) = 0x11;
    *(s32 *) (m1 + 0x10) = *(s32 *) (data_0213e580 + 0xF8);
    *(s16 *) (m1 + 0x14) = 0x4B;
    func_020379ac(m2);
    *(s32 *) (m2 + 0x10) = 0;
    *(s32 *) (m2 + 0x14) = 0x11;
    func_020117e8(*(s32 *) (data_0213e580 + 0xF8), 0x33, m2, (void *) 0);
    func_0201d124(m3);
    func_02019cdc(m4);
    func_0201d56c(m5);
    func_0201d844(m6);
    func_01ffac40(*(u8 **) (arg0 + 4) + 0xE0, arg0);
    *(s16 *) (m3 + 0x30) = 0;
    func_020117e8(*(s32 *) (arg0 + 4), 3, m3, arg0);
    func_020117e8(*(s32 *) (arg0 + 4), 0x22, m5, arg0);
    *(s16 *) (m3 + 0x30) = 0xB3;
    *(s32 *) (m3 + 0x10) = 0x24D;
    func_020117e8(*(s32 *) (arg0 + 4), 3, m3, arg0);
    *(s16 *) (m6 + 0x12) = 0xB3;
    func_020117e8(*(s32 *) (arg0 + 4), 0x23, m6, arg0);
    *(s16 *) (m5 + 0x12) = 0x122;
    *(s16 *) (m5 + 0x10) = 0x123;
    func_020117e8(*(s32 *) (arg0 + 4), 0x22, m5, arg0);
    *(s16 *) (m1 + 0x14) = 0x24;
    func_020117e8(*(s32 *) (arg0 + 4), 0x21, m1, arg0);
    *(s16 *) (m4 + 0x1C) = 0x135;
    *(s32 *) (m4 + 0x28) = *(s32 *) (data_0213e580 + 0xF8);
    func_020117e8(*(s32 *) (arg0 + 4), 0x10, m4, arg0);
    v = *(Vec3 *) (*(u8 **) (data_0213e580 + 0xF8) + 0x78);
    func_02010f18(*(void **) (arg0 + 4), &v, 0);
    func_02018acc(m6);
    func_02018acc(m5);
    func_02018acc(m4);
    func_02018acc(m3);
    func_02018acc(m2);
    func_02018acc(m1);
}
}
