#include "m2c.h"

typedef struct Func02052388Obj {
    u8 unk_00[4];
    u8 unk_04;
} Func02052388Obj;

u8 func_02052388(void *arg0) {
    Func02052388Obj *obj = arg0;
    return obj->unk_04;
}
