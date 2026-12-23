/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020C4070Obj {
    u8 unk_00[0x8];
    u16 unk_08;
} Func020C4070Obj;

s32 func_020c4070(void *arg0) {
    Func020C4070Obj *obj = arg0;
    s32 bit;
    s32 highest;

    highest = 0;
    bit     = 0;
    do {
        if (obj->unk_08 & (1 << bit)) {
            highest = bit;
        }
        bit += 1;
    } while (bit < 0x10);
    return highest;
}
