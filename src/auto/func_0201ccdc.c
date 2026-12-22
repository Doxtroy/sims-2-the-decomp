#include "m2c.h"

typedef struct Func0201CCDCObj {
    u8 unk_00[0x14];
    s8 unk_14;
} Func0201CCDCObj;

void func_0201ccdc(void *arg0) {
    Func0201CCDCObj *obj = arg0;

    obj->unk_14 = 0;
}
