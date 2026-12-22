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
extern void *data_0213f84c;
extern S16 data_02117560;
extern S16 data_02117558;
extern S16 data_02117550;
extern S16 data_0211755c;
extern S16 data_02117554;
extern S16 data_02117568;
extern S16 data_02117564;

void func_020bc930(void *, u32, s32);
void func_0203cf38(s32);
void func_0203ce4c(u32);
void func_0203d190(s32, S16);
void func_0203e1c4(s32, s32, s32, s32, s32, s32, A16, B8, s32);
void func_0203c070(s32, s32);
void func_0203bbd8(s32, Fx, Fx, Fx);
void func_0203bb80(s32, Fx, Fx, Fx);
void func_0204eec4(s32, s32);
void func_0204ee78(s32, s32);
void func_0203c4c8(void);
void func_0203cb90(s32, s32);
void func_0203c2bc(s32, s32);
void func_0203c24c(s32, s32);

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
    func_0203e1c4(idx, id, a2, a3, a4, a5, av, bv, 0);
}

static inline void Setup(s32 idx, s32 id, s32 a2, s32 a3, s32 a4, s32 a5) {
    Setup2(idx, id, a2, a3, a4, a5);
}

void func_02003b94(u8 *arg0) {
    arg0[0x3d9] = 0;
    arg0[0x3d4] = 1;
    arg0[0x3d5] = 1;
    Swap();
    func_020bc930(data_0213f84c, 4, 0);
    Swap();
    func_0203cf38(0);
    func_0203ce4c(0x1000);
    func_0203d190(2, data_02117560);
    Setup(2, 0x1948, 1, 1, 1, 0x100);
    func_0203d190(1, data_02117558);
    Setup(1, 0x1946, 1, 1, 1, 0x100);
    func_0203c070(1, 0x10000);
    func_0203bbd8(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    func_0203bb80(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    func_0203d190(0, data_02117550);
    Setup(0, 0x1949, 1, 1, 1, 0x100);
    func_0204eec4(2, 0x18);
    func_0204ee78(8, 8);
    Swap();
    func_0203cf38(0);
    func_0203c4c8();
    func_0203ce4c(0x1000);
    func_0203d190(0, data_0211755c);
    Setup(0, 0x19d9, 1, 0, 0, 0x10);
    func_0203d190(1, data_02117554);
    func_0203cb90(1, 0);
    Setup(1, 0x19de, 1, 0, 0, 0x10);
    func_0203d190(2, data_02117568);
    func_0203cb90(2, 0);
    Setup(2, 0x19df, 1, 0, 0, 0x10);
    func_0203d190(3, data_02117564);
    Setup(3, 0x19dd, 1, 0, 0, 0x100);
    func_0203c070(3, 0x10000);
    func_0203c2bc(1, 0x80000);
    func_0203c24c(1, -0x80000);
    func_0203c24c(2, -0x2a0000);
    func_0203bbd8(2, MkFx(0), MkFx(0x199), MkFx(0x64000));
    func_0203bb80(2, MkFx(0), MkFx(0x199), MkFx(0x64000));
    func_0203c070(2, 0x10000);
    func_0203c070(1, 0x10000);
    func_0203bbd8(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    func_0203bb80(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    *(volatile u16 *) 0x4000050 = 0xf10;
    func_0204ee78(8, 8);
    Swap();
    arg0[0x2f7] = 0;
    arg0[0x2f8] = 0;
    arg0[0x306] = 0;
    arg0[0x2f9] = 0;
    arg0[0x307] = 0;
}
