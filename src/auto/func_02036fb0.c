/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213e434;
extern u8 data_0213e580;
extern void func_0201d124(void *p);
extern void func_0201d844(void *p);
extern void func_0201d56c(void *p);
extern void func_020276c8(void *p);
extern void func_02028c84(void *p);
extern void func_0206466c(u8 *a, s32 b, s32 c);
extern void func_020117e8(u8 *o, s32 a, void *p, s32 b);
extern s32 func_0200e1ac(s32 a, s32 b);
extern void func_0203734c(u8 *a);
extern void func_02018acc(void *p);

void func_02036fb0(u8 *arg0) {
    u8 fr[0xb8];
    u8 *g;

    func_0201d124(fr + 0x8);
    func_0201d844(fr + 0x44);
    func_0201d56c(fr + 0x5c);
    func_020276c8(fr + 0x80);
    func_02028c84(fr + 0x9c);
    g = *(u8 **) &data_0213e434;
    if (*(s32 *) (g + 0x2f60) >= 200) {
        func_0206466c(g, 0x31, 1);
    } else {
        func_0206466c(g, 0x32, 1);
    }
    func_020117e8(*(u8 **) (arg0 + 4), 0x34, fr + 0x9c, 0);
    *(u16 *) (fr + 0x94) = 0x4b;
    *(s32 *) (fr + 0x90) = *(s32 *) (arg0 + 4);
    *(s32 *) (fr + 0x98) = *(s32 *) (arg0 + 0x2c);
    func_020117e8(*(u8 **) (arg0 + 4), 0x21, fr + 0x80, 0);
    *(u16 *) (fr + 0x56) = 0x7f;
    *(u8 *) (fr + 0x54)  = 0;
    *(u8 *) (fr + 0x5a)  = 1;
    func_020117e8(*(u8 **) (arg0 + 4), 0x23, fr + 0x44, 0);
    *(u16 *) (fr + 0x6c) = 0x112;
    *(u16 *) (fr + 0x78) = 200;
    func_020117e8(*(u8 **) (arg0 + 4), 0x22, fr + 0x5c, 0);
    if (*(s32 *) (arg0 + 0x28) != 5) {
        *(u16 *) (fr + 0x38) = 0x13;
        *(u8 *) (fr + 0x3b)  = 1;
        func_020117e8(*(u8 **) (arg0 + 4), 3, fr + 0x8, 0);
        *(u16 *) (fr + 0x38) = 0x12;
        *(u8 *) (fr + 0x3b)  = 0;
        *(s32 *) (fr + 0x18) = func_0200e1ac(*(s32 *) (*(u8 **) &data_0213e580 + 0xf8), 8);
        func_020117e8(*(u8 **) (arg0 + 4), 3, fr + 0x8, 0);
    }
    *(s32 *) (fr + 0xb0) = 9;
    *(s32 *) (fr + 0x0)  = 0x88;
    *(s32 *) (fr + 0x4)  = 0x88;
    *(s32 *) (fr + 0xac) = 0x88;
    func_020117e8(*(u8 **) (arg0 + 4), 0x34, fr + 0x9c, 0);
    func_0203734c(arg0);
    func_02018acc(fr + 0x9c);
    func_02018acc(fr + 0x80);
    func_02018acc(fr + 0x5c);
    func_02018acc(fr + 0x44);
    func_02018acc(fr + 0x8);
}
