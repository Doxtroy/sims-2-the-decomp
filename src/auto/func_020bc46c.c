#include "m2c.h"

typedef struct Func020BC46CObj {
    u8 unk_00[0x10];
    u8 unk_10;
} Func020BC46CObj;

s32 func_020bc46c(void *arg0) {
    Func020BC46CObj *obj = arg0;

    if (obj->unk_10 != 0) {
        return 1;
    }
    return 0;
}
