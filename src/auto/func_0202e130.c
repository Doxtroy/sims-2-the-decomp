/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_020276c8(void *);
void func_020117e8(u8 *, s32, void *, s32);
void func_02039810(void *);
void func_02018af8(u8 *, s32, void *, s32);
void func_02048108(u8 *, s32, s32, s32, s32, s32);
void func_02018acc(void *);
void func_02084cf8(u8 *);
s32 func_02064644(u8 *, s32);
void func_0206466c(u8 *, s32, s32);
extern u8 *data_02139fa4;
extern u8 *data_0213e580;
extern u8 *data_0213e434;

s32 func_0202e130(u8 *arg0, s32 arg1, u8 *arg2) {
    u8 buf[0x74];
    u8 *g;

    switch (arg1) {
        case 10:
        case 11:
            func_020276c8(buf);
            *(u8 **) (buf + 0x10) = *(u8 **) (arg0 + 4);
            *(u16 *) (buf + 0x14) = 0x3d;
            func_020117e8(arg2, 0x21, buf, 0);
            func_02039810(buf + 0x1c);
            *(u8 **) (buf + 0x1c + 0x44) = *(u8 **) (arg0 + 4);
            *(u16 *) (buf + 0x1c + 0x4c) = 0x135;
            buf[0x1c + 0x24]             = 0;
            buf[0x1c + 0x28]             = 0;
            *(u16 *) (buf + 0x1c + 0x4e) = 0x59;
            *(u16 *) (buf + 0x1c + 0x50) = 0x5a;
            *(u16 *) (buf + 0x1c + 0x52) = 0x5b;
            *(u16 *) (buf + 0x1c + 0x54) = 0x1a;
            buf[0x1c + 0x56]             = 0x14;
            func_02018af8(arg2 + 0x128, 0xd, buf + 0x1c, 2);
            func_02048108(data_02139fa4, 0x12, 1, (s32) ((arg1 == 10) ? (char *) 0 : (char *) 1), 0, 0);
            func_02018acc(buf + 0x1c);
            func_02018acc(buf);
            return 2;
        case 0x3d:
            func_02084cf8(*(u8 **) (data_0213e580 + 0xfc));
            if (func_02064644(data_0213e434, 0x51) != 0 && func_02064644(data_0213e434, 0x52) == 0) {
                func_0206466c(data_0213e434, 0x52, 1);
                g                    = data_02139fa4;
                *(s32 *) (g + 0xe38) = 0x6e2;
                *(s32 *) (g + 0xe3c) = -1;
                g[0xe40]             = 0;
            }
            return 2;
        default:
            return 0;
    }
}
