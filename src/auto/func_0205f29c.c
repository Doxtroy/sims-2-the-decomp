/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0205F29CObj {
    u8 unk_00[0x8];
    u8 unk_08[0x21];
} Func0205F29CObj;

u16 func_0205f29c(s32 arg0) {
    Func0205F29CObj *obj = (Func0205F29CObj *) arg0;
    u16 sum;
    u8 value;
    u8 i;

    sum = 0;
    i   = 0;
    do {
        value = obj->unk_08[i];
        i += 1;
        sum += value;
    } while ((u32) i < 0x21U);
    return sum;
}
