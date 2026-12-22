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
void func_0203cd5c(s32);
M2C_UNK func_0203c24c(s32, s32);
M2C_UNK func_0203c2bc(s32, s32);
M2C_UNK func_0203c578(s32, s32, s32, s32, s32, s32, s32);
M2C_UNK func_0203cb90(s32, s32);
M2C_UNK func_0203d190(s32, S16);
M2C_UNK func_0203de24(S16, s32, s32, s32, s32, s32, s32, A16, B8, s32);
M2C_UNK func_020515f4(s32, s32, s32, s32, s32, s32);
M2C_UNK func_020519b4(s32);
M2C_UNK func_020519d8(s32, s32, s32);
M2C_UNK func_02051b08(S16);
s32 func_020521e0(s32);
extern S16 data_0211754c;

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
        func_0203cd5c(3);
        arg0[0x306] = 0;
        arg0[0x2f9] = 0;
    }
    if (arg0[0x307] != 0) {
        return;
    }
    sv = data_0211754c;
    func_0203d190(3, sv);
    func_0203cb90(3, 0);
    pb    = (u8 *) &bv;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &av;
    pa[0] = 0;
    pa[1] = 0;
    func_0203de24(sv, 0x19d1, 1, 0, 0, 0, 0x10, av, bv, 3);
    func_0203c578(3, 1, 0xd, 0, 0, 0x12, 0x12);
    func_020519d8(3, 0, -1);
    func_02051b08(sv);
    func_020519b4(0xC);
    func_020515f4(0xA, 8, 8, 0x80, func_020521e0(arg1), 0);
    func_0203c2bc(3, -0x380000);
    func_0203c24c(3, -0x200000);
    arg0[0x306] = 1;
    arg0[0x2f7] = 1;
    arg0[0x2f8] = 1;
    arg0[0x2f9] = 1;
}
