/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_020c7f78(void);
void func_020165b4(s32, s32);
void func_020cad20(u8 *);
void func_020ca75c(u8 *);
void func_020ca100(u8 *);
void func_020c9c78(u8 *);
s32 func_020480f0(s32, s32);
extern u8 data_0213df5c;
extern u8 data_02141fe4;
extern u8 data_02139a84;

void func_020cb3c0(u8 *arg0) {
    s32 st;
    s32 r;

    if (*(s32 *) (*(u8 **) &data_0213df5c + 0x4000 + 0x7a4) != 0) {
        *(s32 *) (arg0 + 0x34) += 1;
        if (*(s32 *) (arg0 + 0x34) >= 0x14) {
            *(s32 *) (arg0 + 0x34) = 0;
            r                      = func_020c7f78();
            if (r != *(s32 *) (arg0 + 0x3C)) {
                *(s32 *) (arg0 + 0x3C) = r;
                func_020165b4(*(s32 *) (arg0 + 0x40), (*(s32 *) (arg0 + 0x3C) + 1) & 0xFF);
            }
        }
    }
    *(s32 *) (arg0 + 0x28) = *(s32 *) (arg0 + 0x24);
    *(u8 *) &data_02141fe4 = 0;
    st                     = *(s32 *) (arg0 + 0x24);
    switch (st) {
        case 0:
            func_020cad20(arg0);
            break;
        case 1:
        case 2:
        case 3:
            func_020ca75c(arg0);
            break;
        case 4:
            func_020ca100(arg0);
            break;
        case 5:
            func_020c9c78(arg0);
            break;
    }
    st = *(s32 *) (arg0 + 0x28);
    if (*(s32 *) (arg0 + 0x24) == st) {
        return;
    }
    switch (st) {
        case 0:
            func_020480f0(*(s32 *) &data_02139a84, 1);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
    }
}
