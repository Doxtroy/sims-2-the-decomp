#include "m2c.h"

typedef struct Func02077F9CObj {
    u8 unk_000[0x9E0];
    s32 unk_9E0;
} Func02077F9CObj;

void func_02077f9c(void *arg0, s32 arg1) {
    ((Func02077F9CObj *) arg0)->unk_9E0 = arg1;
}
