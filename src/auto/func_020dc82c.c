/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020dc82cObj {
    u8 unk_000[0x264];
    s32 unk_264;
    u8 unk_268[0x34];
    s32 unk_29C;
} Func020dc82cObj;

void func_020dc82c(void *arg0, s32 arg1) {
    Func020dc82cObj *obj = arg0;
    s32 temp_r3;

    temp_r3 = obj->unk_264;
    if (temp_r3 == 0) {
        return;
    }
    obj->unk_29C = obj->unk_29C + (arg1 - temp_r3);
    obj->unk_264 = 0;
}
