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
    void *p;
    u8 pad[0x10];
} Ent;

void func_020168a4(void *, s32);
void func_0203cdd4(s32);
M2C_UNK func_0203c2c4(s32, s32);
M2C_UNK func_0203c334(s32, s32);
M2C_UNK func_0203c5f0(s32, s32, s32, s32, s32, s32, s32);
M2C_UNK func_0203cc08(s32, s32);
M2C_UNK func_0203d208(s32, S16);
M2C_UNK func_0203de9c(S16, s32, s32, s32, s32, s32, s32, A16, B8, s32);
M2C_UNK func_0205166c(s32, s32, s32, s32, s32, s32);
M2C_UNK func_02051a2c(s32);
M2C_UNK func_02051a50(s32, s32, s32);
M2C_UNK func_02051b80(S16);
s32 func_02052258(s32);
extern S16 data_02117688;

void func_0200367c(u8 *arg0, s32 arg1) {
    S16 sv;
    A16 av;
    B8 bv;
    u8 *pb;
    u16 *pa;
    u8 i;

    if ((arg0[0x2f2] == 0 && arg0[0x2f1] == 0) || arg0[0x2f2] != 0) {
        for (i = 0; i < 10; i++) {
            Ent *e = (Ent *) (arg0 + i * 0x14);
            if (*(void **) ((u8 *) e + 0xc4) != 0) {
                func_020168a4(*(void **) ((u8 *) e + 0xc4), 1);
            }
            if (*(void **) ((u8 *) e + 0x18c) != 0) {
                func_020168a4(*(void **) ((u8 *) e + 0x18c), 1);
            }
        }
    }
    if (*(s8 *) (arg0 + 0x2f7) != 0 && arg0[0x307] == 0) {
        *(s8 *) (arg0 + 0x2f7) = 0;
        func_0203cdd4(3);
        arg0[0x306] = 0;
        arg0[0x2f9] = 0;
    }
    if (arg0[0x307] != 0) {
        return;
    }
    sv = data_02117688;
    func_0203d208(3, sv);
    func_0203cc08(3, 0);
    pb    = (u8 *) &bv;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &av;
    pa[0] = 0;
    pa[1] = 0;
    func_0203de9c(sv, 0x19d1, 1, 0, 0, 0, 0x10, av, bv, 3);
    func_0203c5f0(3, 1, 0xd, 0, 0, 0x12, 0x12);
    func_02051a50(3, 0, -1);
    func_02051b80(sv);
    func_02051a2c(0xC);
    func_0205166c(0xA, 8, 8, 0x80, func_02052258(arg1), 0);
    func_0203c334(3, -0x380000);
    func_0203c2c4(3, -0x200000);
    arg0[0x306] = 1;
    arg0[0x2f7] = 1;
    arg0[0x2f8] = 1;
    arg0[0x2f9] = 1;
}
