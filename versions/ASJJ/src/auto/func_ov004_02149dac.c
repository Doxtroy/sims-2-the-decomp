/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} H;
typedef struct {
    u16 a, b;
} HH;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    s32 v;
} W;
typedef struct {
    s32 a, b;
} V;
typedef struct {
    s32 x, y, z;
} V3;
typedef struct {
    W a;
    volatile s32 b;
} VW;
typedef struct {
    u8 raw[0x10];
    s32 x, y, z;
    u8 raw2[0x14];
} Blk60;
typedef struct {
    u8 raw[0x1c];
    s16 f1c;
    u8 raw2[0x2e];
} Blk90;

extern u16 data_ov004_0214a244;
extern u16 data_ov004_0214a240;
extern s32 data_027e0000;
extern u8 *data_0213e0a8;
extern u8 *data_0213df5c;
extern u8 data_ov004_0214a248[];
extern u8 data_ov004_0214a250[];
extern u8 data_ov004_0214a258[];
extern u8 data_ov004_0214a22c[];
extern u8 data_ov004_0214a224[];

void func_0203cfe4(s32);
void func_0203cef8(s32);
void func_0203d23c(s32, H);
void func_0203e270(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void func_02051dbc(H);
void func_0203cc3c(s32, s32);
void func_0200fb30(u8 *, s32, s32);
void func_020269fc(void *);
void func_020117e8(u8 *, s32, void *, s32);
void func_02019ccc(void *);
void func_02018ac4(void *);
void func_02050718(s32, s32, s32, s32, s32);
void func_02016f38(u8 *, s32, void *, W, s32, s32);
s32 func_02077ec0(u8 *, u32);
s32 func_020646f8(u8 *, s32);
s32 func_0207354c(u8 *, u32);
void func_020165b4(u8 *, s32);
u16 func_02077e18(u8 *, u32);
void *func_0208aeec(s32);

static inline void Mk(u8 *o, s32 id, void *res, s32 x, s32 y) {
    VW v;
    v.b   = y;
    v.a.v = x;
    func_02016f38(o, id, res, v.a, y, 0);
}

void func_ov004_02149dac(u8 *arg0) {
    u16 a1c;
    u16 a1e;
    struct {
        V v30, v38;
        V3 c40, c4c;
        HH hh58;
        B4 bb5c;
        Blk60 b60;
        Blk90 b90;
    } fr;
    u8 *pp;
    s32 *p;
    s32 x, y, z;
    u8 i;
    u8 id;

    a1c = data_ov004_0214a244;
    a1e = data_ov004_0214a240;
    func_0203cfe4(0);
    func_0203cef8(0x1000);
    func_0203d23c(0, *(H *) &a1c);
    pp                = (u8 *) &fr.bb5c;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh58;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    func_0203e270(0, 0x86f, 1, 0, 0, 0x100, fr.hh58, fr.bb5c, 0);
    func_02051dbc(*(H *) &a1e);
    func_0203d23c(1, *(H *) &a1e);
    func_0203cc3c(1, 0);
    arg0[0x24] = 1;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_0200fb30(*(u8 **) (data_0213e0a8 + 0xf8), 1, 0);
    if (arg0[0x26] == 0) {
        *(u8 **) (arg0 + 0x28) = *(u8 **) (data_0213df5c + arg0[0x25] * 0x2c + 0x2208);
        func_020269fc(&fr.b90);
        fr.b90.f1c = 0;
        func_020117e8(*(u8 **) (arg0 + 0x28), 8, &fr.b90, 0);
        func_02019ccc(&fr.b60);
        p        = (s32 *) (*(u8 **) (arg0 + 0x28) + 0x78);
        x        = p[0];
        fr.c40.x = x;
        fr.b60.x = x;
        y        = p[1];
        fr.c40.y = y;
        fr.b60.y = y;
        z        = p[2];
        fr.c40.z = z;
        fr.b60.z = z;
        func_020117e8(*(u8 **) (data_0213e0a8 + 0xf8), 0x10, &fr.b60, 0);
        p        = (s32 *) (*(u8 **) (data_0213e0a8 + 0xf8) + 0x78);
        x        = p[0];
        fr.c4c.x = x;
        fr.b60.x = x;
        y        = p[1];
        fr.c4c.y = y;
        fr.b60.y = y;
        z        = p[2];
        fr.c4c.z = z;
        fr.b60.z = z;
        func_020117e8(*(u8 **) (arg0 + 0x28), 0x10, &fr.b60, 0);
        func_02018ac4(&fr.b60);
        func_02018ac4(&fr.b90);
    }
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_02050718(0x20, 0x22, 0x22, 0x20, 0);
    Mk(arg0 + 0x2c, 1, data_ov004_0214a248, 0xe5000, 0xaa000);
    Mk(arg0 + 0x30, 2, data_ov004_0214a250, 0xe5000, 0xaa000);
    *(u32 *) (*(u8 **) (arg0 + 0x2c) + 4) &= ~1;
    for (i = 0; i < 5; i++) {
        id = data_ov004_0214a22c[i];
        if (func_02077ec0(data_0213df5c + 0x21e4, id) != 0 || (func_020646f8(data_0213df5c, 0x15) == 0 && id == 0x14)) {
            fr.v30.a = 0x14000;
            fr.v30.b = data_ov004_0214a224[i] << 12;
            func_02016f38(arg0 + 0x34 + i * 4, i + 3, data_ov004_0214a258, *(W *) &fr.v30, fr.v30.b, 0);
            if (func_0207354c(data_0213df5c + 0x4200, id) == 0 || (func_020646f8(data_0213df5c, 0x15) == 0 && id == 0x14)) {
                func_020165b4(((u8 **) (arg0 + 0x34))[i], 1);
            }
        } else {
            fr.v38.a = 0x14000;
            fr.v38.b = data_ov004_0214a224[i] << 12;
            func_02016f38(arg0 + 0x34 + i * 4, i + 3, func_0208aeec(func_02077e18(data_0213df5c + 0x21e4, id) + 2),
                          *(W *) &fr.v38, fr.v38.b, 0);
        }
    }
}
