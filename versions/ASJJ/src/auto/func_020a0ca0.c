/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e200;
extern u8 *data_0213e204;
extern u8 *data_0213e208;
extern u8 *data_0213e1fc;
extern u8 *data_0213df5c;
extern u8 data_02124938;

void *func_020468a0(s32, s32, s32);
void *func_02046894(s32, s32, s32);
void func_02046398(void *, s32, s32);
void func_020bb824(u8 *, s32, void *, s32, s32, s32);
void *func_020445ec(s32);

void func_020a0ca0(u8 *arg0) {
    volatile s32 st[8];

    data_0213e200 = func_020468a0(0x2C, 3, 4);
    func_02046398(data_0213e200, 0, 0x2C);
    data_0213e204 = func_02046894(0x4000, 3, 4);
    func_02046398(data_0213e204, 0, 0x4000);
    data_0213e208          = func_02046894(0x1000, 3, 4);
    *(u8 **) data_0213e200 = arg0;
    func_020bb824(*(u8 **) data_0213e200 + 0x1A4, 1, &data_02124938, 8, 0, 0);
    data_0213e1fc                   = func_020445ec(0x9B8);
    *(s32 *) (data_0213e200 + 0x24) = *(s32 *) (data_0213df5c + 0x46a4);
    *(s32 *) (data_0213e200 + 4)    = 0;
    st[0]                           = 0x30000;
    st[4]                           = 0x30000;
    *(s32 *) (data_0213e200 + 8)    = 0x30000;
    st[1]                           = 0x38000;
    st[5]                           = 0x38000;
    *(s32 *) (data_0213e200 + 0xC)  = 0x38000;
    st[2]                           = 0;
    st[6]                           = 0;
    *(s32 *) (data_0213e200 + 0x10) = 0;
    st[3]                           = 0;
    st[7]                           = 0;
    *(s32 *) (data_0213e200 + 0x14) = 0;
    *(s32 *) (data_0213e200 + 0x18) = 0;
    *(s32 *) (data_0213e200 + 0x1C) = 0;
    *(s32 *) (data_0213e200 + 0x20) = 0;
    *(s32 *) (data_0213e200 + 0x28) = -1;
}
