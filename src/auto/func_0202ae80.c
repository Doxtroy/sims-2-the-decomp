/* compiler: 1.2/sp2p3 */
#include "m2c.h"

u8 *_ZN12ValueManager7GetByIdEl();
void func_020117e8();
void func_02018acc(void *);
void func_02019cdc(void *);
void func_0201a49c(void *);
void func_0201ca08(void *);
void func_0201d124(void *);
void func_020269b4(void *);
void func_02026be8(void *);
void func_020276c8(void *);
void func_02034f48(void *);
void func_020b90d8(void *);
extern u8 *data_0213e434;

typedef struct {
    s32 v;
} Fx;

s32 func_0202ae80(u8 *arg0, s32 arg1, u8 *arg2) {
    Fx f00;
    Fx f01;
    Fx f02;
    Fx f03;
    Fx f04;
    Fx f05;
    Fx f06;
    Fx f07;
    Fx f08;
    Fx f09;
    Fx f10;
    Fx f11;
    Fx f12;
    Fx f13;
    Fx f14;
    Fx f15;
    Fx f16;
    Fx f17;
    Fx f18;
    u8 o4C[0x1c];
    u8 o68[0x3c];
    u8 oA4[0x30];
    u8 oD4[0x34];
    u8 o108[0x2c];
    u8 o134[0x1c];
    u8 o150[0x1c];
    u8 o16C[0x1c];
    u8 o188[0x3c];
    u8 o1C4[0x3c];
    u8 o200[0x4c];
    u8 *a;
    u8 *b;

    switch (arg1) {
        case 10:
            func_020269b4(o200);
            func_020276c8(o4C);
            func_0201d124(o68);
            func_02019cdc(oA4);
            func_0201ca08(oD4);
            func_0201a49c(o108);
            func_02026be8(o134);
            *(s32 *) (o134 + 0x10) = 0;
            func_020117e8(arg2, 0x26, o134, arg0);
            *(s16 *) (o4C + 0x14) = 0x2a;
            *(u8 **) (o4C + 0x10) = *(u8 **) (arg0 + 4);
            func_020117e8(arg2, 0x21, o4C, 0);
            *(s32 *) (arg0 + 0x28) = data_0213e434[0x12];
            if (*(s32 *) (arg0 + 0x28) != 5) {
                func_02034f48(o150);
                *(s32 *) (o150 + 0x10) = *(s32 *) (arg0 + 0x28);
                func_020117e8(arg2, 0x3d, o150, 0);
                func_02018acc(o150);
            }
            a                      = _ZN12ValueManager7GetByIdEl(*(u8 **) (arg0 + 4) + 0x24, 1);
            b                      = a + 4;
            f04.v                  = *(s32 *) (a + 4);
            *(Fx *) (o108 + 0x10)  = f04;
            f05.v                  = *(s32 *) (b + 4);
            *(Fx *) (o108 + 0x14)  = f05;
            f06.v                  = *(s32 *) (b + 8);
            *(Fx *) (o108 + 0x18)  = f06;
            f00.v                  = 0x800;
            f02                    = f00;
            *(s32 *) (o108 + 0x1c) = f02.v;
            func_020117e8(arg2, 6, o108, 0);
            *(s16 *) (o200 + 0x1c) = 0x1e;
            *(s16 *) (o200 + 0x30) = 0;
            func_020117e8(arg2, 8, o200, 0);
            *(s16 *) (o4C + 0x14) = 0x2d;
            *(u8 **) (o4C + 0x10) = *(u8 **) (arg0 + 4);
            func_020117e8(arg2, 0x21, o4C, 0);
            *(s16 *) (o68 + 0x30) = 6;
            o68[0x33]             = 0;
            func_020117e8(arg2, 3, o68, 0);
            *(s32 *) (o134 + 0x10) = 2;
            func_020117e8(arg2, 0x26, o134, arg0);
            *(s16 *) (o200 + 0x1c) = 0;
            *(s16 *) (o200 + 0x30) = 5;
            *(s32 *) (o200 + 0x24) = 5;
            func_020117e8(arg2, 8, o200, 0);
            *(s16 *) (o68 + 0x30) = 4;
            o68[0x33]             = 0;
            func_020117e8(arg2, 3, o68, 0);
            a                     = *(u8 **) (arg0 + 4);
            b                     = a + 0x78;
            f07.v                 = *(s32 *) (a + 0x78);
            *(Fx *) (oA4 + 0x10)  = f07;
            f08.v                 = *(s32 *) (b + 4);
            *(Fx *) (oA4 + 0x14)  = f08;
            f09.v                 = *(s32 *) (b + 8);
            *(Fx *) (oA4 + 0x18)  = f09;
            *(s16 *) (oA4 + 0x1c) = 7;
            oA4[0x24]             = 1;
            func_020117e8(arg2, 0x10, oA4, 0);
            a                     = _ZN12ValueManager7GetByIdEl(*(u8 **) (arg0 + 4) + 0x24, 2);
            b                     = a + 4;
            f10.v                 = *(s32 *) (a + 4);
            *(Fx *) (o108 + 0x10) = f10;
            f11.v                 = *(s32 *) (b + 4);
            *(Fx *) (o108 + 0x14) = f11;
            f12.v                 = *(s32 *) (b + 8);
            *(Fx *) (o108 + 0x18) = f12;
            func_020117e8(arg2, 6, o108, 0);
            *(s16 *) (o200 + 0x1c) = 0x14;
            *(s16 *) (o200 + 0x30) = 0;
            *(s32 *) (o200 + 0x24) = -1;
            func_020117e8(arg2, 9, o200, 0);
            *(u8 **) (o4C + 0x10) = *(u8 **) (arg0 + 4);
            *(s16 *) (o4C + 0x14) = 0x2b;
            func_020117e8(arg2, 0x21, o4C, 0);
            if (*(s32 *) (arg0 + 0x28) != 5) {
                func_02034f48(o16C);
                *(s32 *) (o16C + 0x10) = 5;
                func_020117e8(arg2, 0x3d, o16C, 0);
                func_02018acc(o16C);
            }
            a                     = *(u8 **) (arg0 + 4);
            b                     = a + 0x78;
            f13.v                 = *(s32 *) (a + 0x78);
            *(Fx *) (oA4 + 0x10)  = f13;
            f14.v                 = *(s32 *) (b + 4);
            *(Fx *) (oA4 + 0x14)  = f14;
            f15.v                 = *(s32 *) (b + 8);
            *(Fx *) (oA4 + 0x18)  = f15;
            *(s16 *) (oA4 + 0x1c) = 7;
            oA4[0x24]             = 0;
            func_020117e8(arg2, 0x10, oA4, 0);
            oD4[0x2e]             = 1;
            f01.v                 = 0x1000;
            f03                   = f01;
            *(s32 *) (oD4 + 0x24) = f03.v;
            a                     = _ZN12ValueManager7GetByIdEl(*(u8 **) (arg0 + 4) + 0x24);
            b                     = a + 4;
            f16.v                 = *(s32 *) (a + 4);
            *(Fx *) (oD4 + 0x10)  = f16;
            f17.v                 = *(s32 *) (b + 4);
            *(Fx *) (oD4 + 0x14)  = f17;
            f18.v                 = *(s32 *) (b + 8);
            *(Fx *) (oD4 + 0x18)  = f18;
            func_020117e8(arg2, 0x1b, oD4, 0);
            func_02018acc(o134);
            func_02018acc(o108);
            func_02018acc(oD4);
            func_02018acc(oA4);
            func_02018acc(o68);
            func_02018acc(o4C);
            func_02018acc(o200);
            return 2;
        case 43:
            func_0201d124(o188);
            *(s16 *) (o188 + 0x30) = 0x29;
            o188[0x33]             = 1;
            func_020117e8(*(u8 **) (arg0 + 4), 3, o188, 0);
            *(s16 *) (o188 + 0x30) = 0xc8;
            func_020117e8(*(u8 **) (arg0 + 4), 3, o188, 0);
            *(s16 *) (o188 + 0x30) = 0x28;
            o188[0x33]             = 0;
            func_020117e8(*(u8 **) (arg0 + 4), 3, o188, 0);
            a                = *(u8 **) (arg0 + 4);
            *(s32 *) (a + 4) = *(s32 *) (a + 4) & ~4;
            func_02018acc(o188);
            return 2;
        case 45:
            func_0201d124(o1C4);
            func_020b90d8(*(u8 **) (arg0 + 4) + 0x14c);
            *(s16 *) (o1C4 + 0x30) = 0x2a;
            func_020117e8(*(u8 **) (arg0 + 4), 3, o1C4, 0);
            func_02018acc(o1C4);
            return 2;
        case 42:
            a                = *(u8 **) (arg0 + 4);
            *(s32 *) (a + 4) = *(s32 *) (a + 4) | 4;
            return 2;
        default:
            return 0;
    }
}
