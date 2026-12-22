#include "m2c.h"

typedef struct Func0206E2FCObj {
    u8 unk_00[0xA];
    u16 unk_0A;
} Func0206E2FCObj;

u16 func_0206e2fc(void *arg0) {
    Func0206E2FCObj *obj = arg0;

    return obj->unk_0A;
}
