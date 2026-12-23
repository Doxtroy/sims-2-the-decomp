#include "m2c.h"

typedef struct Func0208484CObj {
    u8 unk_00[0x3C];
    s32 unk_3C;
} Func0208484CObj;

M2C_UNK func_02052cd0(s32);                         /* extern */

void func_0208484c(void *arg0) {
    Func0208484CObj *obj = arg0;

    func_02052cd0(obj->unk_3C);
}
