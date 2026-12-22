#include "m2c.h"

typedef struct Func0206E2C8Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
} Func0206E2C8Obj;

s32 func_0206e2c8(void *arg0) {
    return (((Func0206E2C8Obj *) arg0)->unk_0A * 2) + 2;
}
