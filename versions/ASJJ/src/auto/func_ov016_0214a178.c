/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

extern u16 data_ov016_0214a564;
extern u16 data_ov016_0214a560;
extern u16 data_ov016_0214a56c;
extern u16 data_ov016_0214a574;
extern s32 data_0213f4b4;
extern s32 data_027e0000;
extern s32 data_027e0004;
extern u8 data_027e0014[];

extern void func_020bc52c(s32, s32, s32);
extern void func_0203c574(void);
extern void func_020105d0(u8 *);
extern void func_0203cfe4(s32);
extern void func_0203d23c(s32, U16One);
extern void func_0203e270(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void func_020d4f38(s32);
extern void func_02051b54(s32, s32, s32);
extern void func_0203cef8(s32);
extern void func_02051dbc(U16One);
extern void func_0203cc3c(s32, s32);
extern s32 func_020524a8(s32);
extern void func_0205134c(s32, s32, s32, s32, s32);

void func_ov016_0214a178(u8 *arg0) {
    U16One a14, a18, a1a, a1c;
    U16Pair p26;
    U8Quad q2a;
    U16Pair p2e;
    U8Quad q32;
    U16Pair p36;
    U8Quad q3a;
    u8 *pp;
    u16 *ph;
    u8 i;

    data_027e0004 |= 0x400000;
    a14.v = data_ov016_0214a56c;
    a18.v = data_ov016_0214a564;
    a1a.v = data_ov016_0214a560;
    a1c.v = data_ov016_0214a574;
    func_020bc52c(data_0213f4b4, 4, 0);
    func_0203c574();
    func_020105d0(data_027e0014 + data_027e0000 * 0x34);
    func_0203d23c(1, a14);
    pp    = (u8 *) &q2a;
    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    ph    = (u16 *) &p26;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e270(1, 0x1ec8, 0, 0, 0, 0x100, p26, q2a, 0);
    func_020d4f38(0);
    func_02051b54(3, 0, 0);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_0203c574();
    func_020105d0(data_027e0014 + data_027e0000 * 0x34);
    func_0203cef8(0x1000);
    func_0203cfe4(0);
    func_0203d23c(2, a18);
    pp    = (u8 *) &q32;
    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    ph    = (u16 *) &p2e;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e270(2, 0x1ebe, 1, 0, 0, 0x100, p2e, q32, 0);
    func_0203d23c(1, a1a);
    pp    = (u8 *) &q3a;
    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    ph    = (u16 *) &p36;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e270(1, 0x1ebf, 1, 0, 0, 0x100, p36, q3a, 0);
    func_0203d23c(0, a1c);
    func_02051dbc(a1c);
    func_0203cc3c(0, 0);
    i = 0;
    do {
        u8 *t = arg0 + i * 4;
        i++;
        *(s32 *) (t + 0x28) = 0;
        *(s32 *) (t + 0x38) = 0;
    } while (i < 4);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    *(s8 *) (arg0 + 0x26) = -1;
    arg0[0x24]            = 0;
    arg0[0x25]            = 0;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_02051b54(3, 0, 0);
    func_0205134c(1, 0x80, 0xaf, func_020524a8(5), 1);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}
