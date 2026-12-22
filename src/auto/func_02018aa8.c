#include "m2c.h"

typedef struct Func02018aa8Obj {
    u16 unk_00;
    u8 unk_02;
    s32 unk_04;
    s32 unk_08;
} Func02018aa8Obj;

void func_02018aa8(void *arg0, void *arg1) {
    Func02018aa8Obj *dst = (Func02018aa8Obj *) arg0;
    Func02018aa8Obj *src = (Func02018aa8Obj *) arg1;

    dst->unk_00 = src->unk_00;
    dst->unk_02 = src->unk_02;
    dst->unk_04 = src->unk_04;
    dst->unk_08 = src->unk_08;
}
