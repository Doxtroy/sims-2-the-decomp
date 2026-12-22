/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ED15CObj {
    u8 unk_00[0x8];
    u16 unk_08;
    u16 unk_0A;
    s16 unk_0C;
    u8 unk_0E[0x2];
    s32 unk_10;
} Func020ED15CObj;

void func_020ed15c(void *arg0) {
    Func020ED15CObj *obj = arg0;

    obj->unk_0A = 0;
    obj->unk_08 = obj->unk_0A;
    obj->unk_0C = 0;
    obj->unk_10 = 0;
}
