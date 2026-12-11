#include "m2c.h"

typedef struct Func020480E8Obj {
    u8 unk_000[0xE30];
    s32 unk_E30;
} Func020480E8Obj;

s32 func_020480e8(void *arg0) {
    Func020480E8Obj *obj = (Func020480E8Obj *) arg0;

    return obj->unk_E30;
}
