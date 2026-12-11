#include "m2c.h"

typedef struct Func02048bd8Obj {
    u8 unk_00[4];
    u8 unk_04;
} Func02048bd8Obj;

u8 func_02048bd8(void *arg0) {
    Func02048bd8Obj *obj = arg0;

    return obj->unk_04;
}
