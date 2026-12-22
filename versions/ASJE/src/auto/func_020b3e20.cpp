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
extern St *data_0213f7e0;
extern void *data_0213f7e4;
extern void *data_0213f7dc;
extern s32 data_0213f7e8;
extern u8 *data_0213e2f4;
extern u8 data_02125f6c[];
void *func_02046814(s32 size, s32 a, s32 b);
void *func_02046808(s32 size, s32 a, s32 b);
void func_0204630c(void *p, s32 v, s32 n);
void func_020bbc28(u8 *p, s32 a, u8 *b, s32 c, s32 d, s32 e);
s32 func_02044560(s32 id);

void func_020b3e20(u8 *arg) {
    data_0213f7e0 = (St *) func_02046814(0x5c, 3, 4);
    func_0204630c(data_0213f7e0, 0, 0x5c);
    data_0213f7e4 = func_02046808(0x4000, 3, 4);
    func_0204630c(data_0213f7e4, 0, 0x4000);
    data_0213f7dc     = func_02046808(0x1000, 3, 4);
    data_0213f7e0->f0 = arg;
    func_020bbc28(data_0213f7e0->f0 + 0x1a4, 1, data_02125f6c, 8, 0, 0);
    data_0213f7e8      = func_02044560(0x1e25);
    data_0213f7e0->f4c = *(s32 *) (data_0213e2f4 + 0x468c);
    data_0213f7e0->f8  = 0;
    data_0213f7e0->f24 = Fx32(0x34000);
    data_0213f7e0->fc  = Fx32(0x34000);
    data_0213f7e0->f10 = Fx32(0x10000);
    data_0213f7e0->f48 = 0;
    data_0213f7e0->f3c = 1;
    data_0213f7e0->f4  = 0;
    data_0213f7e0->f8  = 0;
    data_0213f7e0->f14 = Fx32(0);
    data_0213f7e0->f18 = Fx32(0);
    data_0213f7e0->f50 = 0;
    data_0213f7e0->f28 = -1;
}
}
