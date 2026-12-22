/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213e0a8[];
extern u8 data_02139a84[];
extern u8 data_0213df5c[];
void func_020d54a8(s32);
void func_01ffabc8(void *, s32, s32);
void func_0204811c(void *, s32, s32, s32, s32, s32);
s32 func_02048104(void *);

void func_ov014_0214a5f4(u8 *arg0, s32 arg1) {
    u8 *p;
    u8 *q;
    s32 f;

    if (arg1 == 5) {
        func_020d54a8(0x274);
        func_01ffabc8(*(u8 **) (*(u8 **) data_0213e0a8 + 0xF8) + 0xE0, 8, 0);
        func_0204811c(*(void **) data_02139a84, 0xC, 1, 0, 0, 0);
        return;
    }
    *(s32 *) (arg0 + 0x38) = arg1;
    *(s32 *) (arg0 + 0x3C) = 1;
    *(s32 *) (arg0 + 0x40) = 0;
    *(s32 *) (arg0 + 0x44) = 0x10;
    if (*(s32 *) (arg0 + 0x38) == 0) {
        func_020d54a8(0x274);
    } else {
        func_020d54a8(0x275);
    }
    if (*(s32 *) (arg0 + 0x38) != 4) {
        return;
    }
    if (func_02048104(*(void **) data_02139a84) != 0) {
        return;
    }
    p = *(u8 **) data_0213df5c;
    f = *(s32 *) p;
    if ((f & 0x20000) == 0 && *(s32 *) (p + 0x7c) >= 0x19) {
        *(volatile s32 *) p |= 0x20000;
        q                    = *(u8 **) data_02139a84;
        *(s32 *) (q + 0xE38) = 0x996;
        *(s32 *) (q + 0xE3C) = -1;
        *(u8 *) (q + 0xE40)  = 0;
        return;
    }
    if ((f & 0x40000) != 0) {
        return;
    }
    p = *(u8 *volatile *) data_0213df5c;
    if (*(s32 *) (p + 0x80) < 0x19) {
        return;
    }
    *(volatile s32 *) p |= 0x40000;
    q                    = *(u8 **) data_02139a84;
    *(s32 *) (q + 0xE38) = 0x996;
    *(s32 *) (q + 0xE3C) = -1;
    *(u8 *) (q + 0xE40)  = 0;
}
