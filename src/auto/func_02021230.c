#include "m2c.h"

typedef struct Func02021230Obj {
    u8 unk_00[0x29];
    s8 unk_29;
} Func02021230Obj;

void func_02021230(void *arg0) {
    Func02021230Obj *obj = arg0;

    obj->unk_29 = -1;
}
