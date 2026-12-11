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

struct St {
    u8 *f0;
    s32 f4;
    s32 f8;
    Fx32 fc;
    Fx32 f10;
    Fx32 f14;
    Fx32 f18;
    u8 pad1c[0x24 - 0x1c];
    Fx32 f24;
    s32 f28;
    u8 pad2c[0x3c - 0x2c];
    s32 f3c;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    s32 f4c;
    s32 f50;
    u8 pad54[0x5c - 0x54];
};

extern "C" {
extern St *data_0213f920;
extern void *data_0213f924;
extern void *data_0213f91c;
extern s32 data_0213f928;
extern u8 *data_0213e434;
extern u8 data_021260a8[];
void *func_0204688c(s32 size, s32 a, s32 b);
void *func_02046880(s32 size, s32 a, s32 b);
void func_02046384(void *p, s32 v, s32 n);
void func_020bbcf0(u8 *p, s32 a, u8 *b, s32 c, s32 d, s32 e);
s32 func_020445d8(s32 id);

void func_020b3ee8(u8 *arg) {
    data_0213f920 = (St *) func_0204688c(0x5c, 3, 4);
    func_02046384(data_0213f920, 0, 0x5c);
    data_0213f924 = func_02046880(0x4000, 3, 4);
    func_02046384(data_0213f924, 0, 0x4000);
    data_0213f91c     = func_02046880(0x1000, 3, 4);
    data_0213f920->f0 = arg;
    func_020bbcf0(data_0213f920->f0 + 0x1a4, 1, data_021260a8, 8, 0, 0);
    data_0213f928      = func_020445d8(0x1e25);
    data_0213f920->f4c = *(s32 *) (data_0213e434 + 0x468c);
    data_0213f920->f8  = 0;
    data_0213f920->f24 = Fx32(0x34000);
    data_0213f920->fc  = Fx32(0x34000);
    data_0213f920->f10 = Fx32(0x10000);
    data_0213f920->f48 = 0;
    data_0213f920->f3c = 1;
    data_0213f920->f4  = 0;
    data_0213f920->f8  = 0;
    data_0213f920->f14 = Fx32(0);
    data_0213f920->f18 = Fx32(0);
    data_0213f920->f50 = 0;
    data_0213f920->f28 = -1;
}
}
