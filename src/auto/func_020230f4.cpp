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

struct Mode {
    u8 pad0[0x264];
    s32 cur;
    s32 prev;
};

extern "C" {

M2C_UNK func_020276c8(void *);
M2C_UNK func_020379ac(void *);
M2C_UNK func_0201d124(void *);
M2C_UNK func_01ffac40(void *, void *);
s32 func_01ffaf28(void *, s32, s32);
M2C_UNK func_020117e8(s32, s32, void *, void *);
M2C_UNK func_02018acc(void *);
void func_02010f18(void *, Vec3 *, s32);
void func_020bb50c(void);
s32 func_020235a0(void *);
void func_0202339c(u8 *);
s32 func_02021fd4(void *, s32);

extern u8 *data_0213e580;
extern Mode data_02139fb4;

void func_020230f4(u8 *arg0) {
    u8 m1[0x1C];
    Vec3 v;
    u8 m3[0x3C];
    u8 m2[0x1C];
    u8 m4[0x1C];

    func_01ffac40(*(u8 **) (arg0 + 4) + 0xE0, arg0);
    *(u8 *) (arg0 + 0x2B) = 1;
    if (data_02139fb4.cur != 3) {
        data_02139fb4.prev = data_02139fb4.cur;
        data_02139fb4.cur  = 3;
        func_020bb50c();
    }
    if (func_01ffaf28(*(u8 **) (data_0213e580 + 0xF8) + 0xE0, 0x33, 0)) {
        return;
    }
    if (func_020235a0(arg0) == 4) {
        func_0202339c(arg0);
        return;
    }
    func_020276c8(m1);
    *(s32 *) (m1 + 0x18) = 0x11;
    *(s32 *) (m1 + 0x10) = *(s32 *) (data_0213e580 + 0xF8);
    *(s16 *) (m1 + 0x14) = 0x4B;
    v                    = *(Vec3 *) (*(u8 **) (data_0213e580 + 0xF8) + 0x78);
    func_02010f18(*(void **) (arg0 + 4), &v, 0);
    func_0201d124(m3);
    if (func_020235a0(arg0) != 3) {
        *(s16 *) (m3 + 0x30) = 0x76;
        *(s32 *) (m3 + 0x10) = func_02021fd4(arg0, 0);
        func_020117e8(*(s32 *) (arg0 + 4), 3, m3, arg0);
    }
    *(s16 *) (m3 + 0x30) = 0x75;
    *(s32 *) (m3 + 0x10) = func_02021fd4(arg0, 1);
    func_020117e8(*(s32 *) (arg0 + 4), 3, m3, arg0);
    *(s32 *) (m3 + 0x10) = -1;
    if (func_020235a0(arg0) == 0 || func_020235a0(arg0) == 4) {
        func_020379ac(m2);
        *(s32 *) (m2 + 0x10) = 0;
        *(s32 *) (m2 + 0x14) = 0x11;
        func_020117e8(*(s32 *) (data_0213e580 + 0xF8), 0x33, m2, (void *) 0);
        func_02018acc(m2);
    } else {
        func_020379ac(m4);
        *(s32 *) (m4 + 0x10) = 8;
        *(s32 *) (m4 + 0x14) = 0x11;
        func_020117e8(*(s32 *) (data_0213e580 + 0xF8), 0x33, m4, (void *) 0);
        if (func_020235a0(arg0) != 3) {
            *(s16 *) (m3 + 0x30) = 0x14;
            func_020117e8(*(s32 *) (data_0213e580 + 0xF8), 3, m3, arg0);
            *(s16 *) (m3 + 0x30) = 0x13;
            func_020117e8(*(s32 *) (data_0213e580 + 0xF8), 3, m3, arg0);
        }
        *(s16 *) (m3 + 0x30) = 0x12;
        func_020117e8(*(s32 *) (data_0213e580 + 0xF8), 3, m3, arg0);
        func_02018acc(m4);
    }
    func_02018acc(m3);
    func_02018acc(m1);
}
}
