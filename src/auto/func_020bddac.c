#include "m2c.h"

typedef struct Func020BDDACObj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} Func020BDDACObj;

s32 func_020bddac(void *arg0) {
    Func020BDDACObj *obj = (Func020BDDACObj *) arg0;

    return obj->unk_0C - obj->unk_04;
}
