#include "m2c.h"

typedef struct Func020ED48CObj {
    u8 unk_00[0xC];
    u16 unk_0C;
} Func020ED48CObj;

s32 func_020ed48c(void *arg0) {
    Func020ED48CObj *obj = arg0;
    if (obj->unk_0C == 0) {
        return 1;
    }
    return 0;
}
