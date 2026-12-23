#include "m2c.h"

typedef struct Func02107180Obj {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
} Func02107180Obj;

void func_02107180(void *arg0) {
    Func02107180Obj *obj = arg0;

    obj->unk_0          = (s32) (*(u16 *) 0x04000204 & 0xC) >> 2;
    obj->unk_4          = (s32) (*(u16 *) 0x04000204 & 0x10) >> 4;
    *(u16 *) 0x04000204 = (*(u16 *) 0x04000204 & ~0xC) | 0xC;
    *(u16 *) 0x04000204 &= ~0x10;
}
