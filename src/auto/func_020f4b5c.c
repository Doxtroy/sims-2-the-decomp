#include "m2c.h"

typedef struct Func020F4B5CMtx {
    s32 unk_00;
    s32 unk_04;
    u8 unk_08[8];
    s32 unk_10;
    s32 unk_14;
    u8 unk_18[0x18];
    s32 unk_30;
    s32 unk_34;
} Func020F4B5CMtx;

void func_020f4b5c(void *arg0) {
    Func020F4B5CMtx *mtx = arg0;

    mtx->unk_00 = 0x1000;
    mtx->unk_04 = 0;
    mtx->unk_10 = 0;
    mtx->unk_14 = 0x1000;
    mtx->unk_30 = 0;
    mtx->unk_34 = 0;
}
