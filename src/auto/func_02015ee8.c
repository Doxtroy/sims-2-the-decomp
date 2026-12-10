#include "m2c.h"

typedef struct Func02015EE8Pair {
    s32 unk_00;
    s32 unk_04;
} Func02015EE8Pair;

void func_02015ee8(Func02015EE8Pair *arg0, Func02015EE8Pair *arg1) {
    arg0->unk_00 = arg1->unk_00;
    arg0->unk_04 = arg1->unk_04;
}
