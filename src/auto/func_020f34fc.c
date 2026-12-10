/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020F34FCDst {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} Func020F34FCDst;

typedef struct Func020F34FCSrc {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func020F34FCSrc;

void func_020f34fc(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    Func020F34FCDst *dst = arg0;
    Func020F34FCSrc *src = arg1;

    if (arg3 & 4) {
        dst->unk_00 |= 1;
    } else {
        dst->unk_04 = src->unk_00;
        dst->unk_08 = src->unk_04;
        dst->unk_0C = src->unk_08;
    }
    dst->unk_00 |= 0x18;
}
