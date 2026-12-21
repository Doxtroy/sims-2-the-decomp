#include "globals.h"
#include "m2c.h"

typedef struct Func0203A6D4Out {
    u8 unk_00;
    u8 unk_01;
} Func0203A6D4Out;

void func_0203a6d4(s32 arg0, s32 arg1, Func0203A6D4Out *arg2) {
    arg2->unk_00 = *((u8 *) ((s8 *) &data_0211e4c0 + (arg0 * 0x10)) + (arg1 * 4));
    arg2->unk_01 = *((u8 *) ((s8 *) &data_0211e4c1 + (arg0 * 0x10)) + (arg1 * 4));
}
