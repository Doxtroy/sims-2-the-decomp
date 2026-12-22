#include "m2c.h"

typedef struct Func0208488CObj {
    u8 unk_00[0x3C];
    s32 unk_3C;
} Func0208488CObj;

s32 func_0208488c(void *arg0) {
    Func0208488CObj *obj = arg0;
    return obj->unk_3C;
}
