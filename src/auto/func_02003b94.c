/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a;
    u16 b;
} A16;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} B8;
typedef struct {
    s32 v;
} Fx;

extern s32 data_027e0000;
extern void *data_0213f98c;
extern S16 data_0211769c;
extern S16 data_02117694;
extern S16 data_0211768c;
extern S16 data_02117698;
extern S16 data_02117690;
extern S16 data_021176a4;
extern S16 data_021176a0;

void func_020bc9f8(void *, u32, s32);
void func_0203cfb0(s32);
void func_0203cec4(u32);
void func_0203d208(s32, S16);
void func_0203e23c(s32, s32, s32, s32, s32, s32, A16, B8, s32);
void func_0203c0e8(s32, s32);
void func_0203bc50(s32, Fx, Fx, Fx);
void func_0203bbf8(s32, Fx, Fx, Fx);
void func_0204ef3c(s32, s32);
void func_0204eef0(s32, s32);
void func_0203c540(void);
void func_0203cc08(s32, s32);
void func_0203c334(s32, s32);
void func_0203c2c4(s32, s32);

static inline Fx MkFx(s32 v) {
    Fx f;
    f.v = v;
    return f;
}

static inline void Swap(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void Setup2(s32 idx, s32 id, s32 a2, s32 a3, s32 a4, s32 a5) {
    A16 av;
    B8 bv;
    u8 *pb;
    u16 *pa;
    pb    = (u8 *) &bv;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &av;
    pa[0] = 0;
    pa[1] = 0;
    func_0203e23c(idx, id, a2, a3, a4, a5, av, bv, 0);
}

static inline void Setup(s32 idx, s32 id, s32 a2, s32 a3, s32 a4, s32 a5) {
    Setup2(idx, id, a2, a3, a4, a5);
}

void func_02003b94(u8 *arg0) {
    arg0[0x3d9] = 0;
    arg0[0x3d4] = 1;
    arg0[0x3d5] = 1;
    Swap();
    func_020bc9f8(data_0213f98c, 4, 0);
    Swap();
    func_0203cfb0(0);
    func_0203cec4(0x1000);
    func_0203d208(2, data_0211769c);
    Setup(2, 0x1948, 1, 1, 1, 0x100);
    func_0203d208(1, data_02117694);
    Setup(1, 0x1946, 1, 1, 1, 0x100);
    func_0203c0e8(1, 0x10000);
    func_0203bc50(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    func_0203bbf8(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    func_0203d208(0, data_0211768c);
    Setup(0, 0x1949, 1, 1, 1, 0x100);
    func_0204ef3c(2, 0x18);
    func_0204eef0(8, 8);
    Swap();
    func_0203cfb0(0);
    func_0203c540();
    func_0203cec4(0x1000);
    func_0203d208(0, data_02117698);
    Setup(0, 0x19d9, 1, 0, 0, 0x10);
    func_0203d208(1, data_02117690);
    func_0203cc08(1, 0);
    Setup(1, 0x19de, 1, 0, 0, 0x10);
    func_0203d208(2, data_021176a4);
    func_0203cc08(2, 0);
    Setup(2, 0x19df, 1, 0, 0, 0x10);
    func_0203d208(3, data_021176a0);
    Setup(3, 0x19dd, 1, 0, 0, 0x100);
    func_0203c0e8(3, 0x10000);
    func_0203c334(1, 0x80000);
    func_0203c2c4(1, -0x80000);
    func_0203c2c4(2, -0x2a0000);
    func_0203bc50(2, MkFx(0), MkFx(0x199), MkFx(0x64000));
    func_0203bbf8(2, MkFx(0), MkFx(0x199), MkFx(0x64000));
    func_0203c0e8(2, 0x10000);
    func_0203c0e8(1, 0x10000);
    func_0203bc50(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    func_0203bbf8(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    *(volatile u16 *) 0x4000050 = 0xf10;
    func_0204eef0(8, 8);
    Swap();
    arg0[0x2f7] = 0;
    arg0[0x2f8] = 0;
    arg0[0x306] = 0;
    arg0[0x2f9] = 0;
    arg0[0x307] = 0;
}
