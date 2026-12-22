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
extern St *data_0213f448;
extern void *data_0213f44c;
extern void *data_0213f444;
extern s32 data_0213f450;
extern u8 *data_0213df5c;
extern u8 data_02125bd4[];
void *func_020468a0(s32 size, s32 a, s32 b);
void *func_02046894(s32 size, s32 a, s32 b);
void func_02046398(void *p, s32 v, s32 n);
void func_020bb824(u8 *p, s32 a, u8 *b, s32 c, s32 d, s32 e);
s32 func_020445ec(s32 id);

void func_020b3d30(u8 *arg) {
    data_0213f448 = (St *) func_020468a0(0x5c, 3, 4);
    func_02046398(data_0213f448, 0, 0x5c);
    data_0213f44c = func_02046894(0x4000, 3, 4);
    func_02046398(data_0213f44c, 0, 0x4000);
    data_0213f444     = func_02046894(0x1000, 3, 4);
    data_0213f448->f0 = arg;
    func_020bb824(data_0213f448->f0 + 0x1a4, 1, data_02125bd4, 8, 0, 0);
    data_0213f450      = func_020445ec(0x1e25);
    data_0213f448->f4c = *(s32 *) (data_0213df5c + 0x4694);
    data_0213f448->f8  = 0;
    data_0213f448->f24 = Fx32(0x34000);
    data_0213f448->fc  = Fx32(0x34000);
    data_0213f448->f10 = Fx32(0x10000);
    data_0213f448->f48 = 0;
    data_0213f448->f3c = 1;
    data_0213f448->f4  = 0;
    data_0213f448->f8  = 0;
    data_0213f448->f14 = Fx32(0);
    data_0213f448->f18 = Fx32(0);
    data_0213f448->f50 = 0;
    data_0213f448->f28 = -1;
}
}
