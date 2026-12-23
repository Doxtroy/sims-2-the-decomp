#include "m2c.h"

typedef struct Func0206FA7CObj {
    s32 unk_00;
    s32 unk_04;
} Func0206FA7CObj;

void func_0206fa7c(void *arg0, s32 *arg1, s32 *arg2) {
    Func0206FA7CObj *obj = (Func0206FA7CObj *) arg0;

    obj->unk_00 = *arg1;
    obj->unk_04 = *arg2;
}
