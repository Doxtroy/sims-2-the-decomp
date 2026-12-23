#include "m2c.h"

/* Element constructor: func_020b8c18 builds an array of these, 0x14 bytes each. */
typedef struct Func020B8C9CObj {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    u8 unk_03[0x11];
} Func020B8C9CObj;

void func_020b8c9c(void *arg0) {
    Func020B8C9CObj *obj = arg0;

    obj->unk_00 = 0x1F;
    obj->unk_01 = 0;
    obj->unk_02 = 0;
}
