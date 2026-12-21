/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s8 c1c;
    s8 c1d;
    s8 c1e;
    s8 c1f;
    s32 f20;
    s16 h24;
    s8 c26;
    s8 c27;
    s32 f28;
    s32 f2c;
    s16 h30;
    s16 h32;
    s8 c34;
    s8 c35;
    s8 c36;
    u8 p37;
    s32 f38;
    s16 h3c;
    u8 p3e[2];
    u8 p40[4];
    s8 c44;
    u8 p45[3];
    s32 f48;
} Blk;

typedef struct {
    u8 pad[0x10];
    s32 h;
    s32 m;
    s32 s;
} Clock;

void func_020828ac(void *, u8, s32);
void func_02079d58(void *, Blk *);
s32 func_020f5cc0(s32 a, s32 b);
extern u8 *data_0213e434;

void func_02062988(s32 arg0, s32 arg1) {
    Blk b1;
    Blk b2;
    u8 *base;
    Clock *c;
    s32 h, m, s;

    func_020828ac(data_0213e434 + 0x21dc + arg1 * 0x2c, 1, 0);
    func_020828ac(data_0213e434 + 0x21dc + arg0 * 0x2c, 1, 0);

    base   = data_0213e434;
    b1.f0  = 0x80000000;
    b1.f4  = 0x80000000;
    b1.f8  = 0x80000000;
    b1.f20 = 0;
    b1.h24 = 0;
    b1.c26 = 1;
    b1.c27 = 0;
    b1.f28 = 0x47;
    b1.fc  = 0;
    b1.f10 = 0;
    b1.f14 = 0;
    b1.f18 = 0;
    b1.c1d = 0;
    b1.c1c = 0;
    b1.c1e = 0;
    b1.c1f = 0;
    b1.c44 = 0;
    b1.h3c = 0;
    b1.f2c = 0;
    b1.h30 = 0;
    b1.h32 = 0;
    b1.c34 = 0;
    b1.c35 = 1;
    b1.c36 = 0;
    b1.f38 = 0;
    b1.f48 = -1;
    b1.f0  = *(s32 *) (base + 0x480C) + 0xe10;
    b1.c36 = 0;
    b1.f2c = 0x896;
    b1.c34 = 1;
    b1.h32 = 0xd;
    b1.h30 = arg0;
    func_02079d58(data_0213e434 + 0x21DC, &b1);

    b2.f0  = 0x80000000;
    b2.f4  = 0x80000000;
    b2.f8  = 0x80000000;
    b2.f20 = 0;
    b2.h24 = 0;
    b2.c26 = 1;
    b2.c27 = 0;
    b2.f28 = 0x47;
    b2.fc  = 0;
    b2.f10 = 0;
    b2.f14 = 0;
    b2.f18 = 0;
    b2.c1d = 0;
    b2.c1c = 0;
    b2.c1e = 0;
    b2.c1f = 0;
    b2.c44 = 0;
    b2.h3c = 0;
    b2.f2c = 0;
    b2.h30 = 0;
    b2.h32 = 0;
    b2.c34 = 0;
    b2.c35 = 1;
    b2.c36 = 0;
    b2.f38 = 0;
    b2.f48 = -1;
    c      = (Clock *) (data_0213e434 + 0x47f0);
    h      = c->h + 1;
    s      = c->s;
    m      = c->m;
    if (b2.f0 < 0) {
        b2.f0 -= func_020f5cc0(b2.f0 + 0x80000000, 86400);
    } else {
        b2.f0 -= func_020f5cc0(b2.f0, 86400);
    }
    b2.f0 += s + (m * 60 + h * 3600);
    b2.c36 = 0;
    b2.f2c = 0x896;
    b2.c34 = 1;
    b2.h32 = 0xd;
    b2.h30 = arg1;
    func_02079d58(data_0213e434 + 0x21DC, &b2);
}
