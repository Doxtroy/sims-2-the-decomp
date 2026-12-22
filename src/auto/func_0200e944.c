#include "m2c.h"

typedef struct Func0200E944Obj {
    u8 unk_000[0x232];
    u16 unk_232;
} Func0200E944Obj;

u16 func_0200e944(void *arg0) {
    Func0200E944Obj *obj = arg0;
    return obj->unk_232;
}
