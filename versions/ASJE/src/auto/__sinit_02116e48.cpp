/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

struct Vec2 {
    s32 x, y;
};

struct Vec3 {
    s32 x, y, z;
};

struct Mtx44 {
    s32 m[4][4];
};

static inline void SetMtx(Mtx44 *p, Fx32 a00, Fx32 a01, Fx32 a02, Fx32 a03, Fx32 a10, Fx32 a11, Fx32 a12, Fx32 a13, Fx32 a20,
                          Fx32 a21, Fx32 a22, Fx32 a23, Fx32 a30, Fx32 a31, Fx32 a32, Fx32 a33) {
    p->m[0][0] = a00.v;
    p->m[0][1] = a01.v;
    p->m[0][2] = a02.v;
    p->m[0][3] = a03.v;
    p->m[1][0] = a10.v;
    p->m[1][1] = a11.v;
    p->m[1][2] = a12.v;
    p->m[1][3] = a13.v;
    p->m[2][0] = a20.v;
    p->m[2][1] = a21.v;
    p->m[2][2] = a22.v;
    p->m[2][3] = a23.v;
    p->m[3][0] = a30.v;
    p->m[3][1] = a31.v;
    p->m[3][2] = a32.v;
    p->m[3][3] = a33.v;
}

extern "C" {
extern s32 data_027e1104;
extern s32 data_027e1108;
extern s32 data_027e110c;
extern s32 data_027e1110;
extern s32 data_027e1114;
extern s32 data_027e1118;
extern s32 data_027e111c;
extern s32 data_027e1120;
extern s32 data_027e1124;
extern s32 data_027e1128;
extern s32 data_027e112c;
extern s32 data_027e1130;
extern Vec2 data_027e1134;
extern Vec3 data_027e113c;
extern Vec3 data_027e1148;
extern Vec3 data_027e1154;
extern Mtx44 data_027e1160;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02116e48(void) {
    SetMtx(&data_027e1160, 0x1000, 0, 0, 0, 0, 0x1000, 0, 0, 0, 0, 0x1000, 0, 0, 0, 0, 0x1000);
    data_027e112c   = 0x3243;
    data_027e1134.x = 0;
    data_027e1134.y = 0;
    data_027e113c.x = 0;
    data_027e113c.y = 0;
    data_027e113c.z = 0;
    data_027e1148.x = 0;
    data_027e1148.y = 0;
    data_027e1148.z = 0;
    data_027e1154.x = 0x1000;
    data_027e1154.y = 0x1000;
    data_027e1154.z = 0x1000;
    data_027e1128   = 0x199;
    data_027e1124   = 0;
    data_027e1120   = 0x800;
    data_027e1108   = 0x1000;
    data_027e1104   = 0;
    data_027e111c   = 0x3243;
    data_027e1130   = 0x165;
    data_027e1110   = 0x860;
    data_027e1118   = 0xC90;
    data_027e1114   = 0x1921;
    data_027e110c   = 0x6486;
}
}
