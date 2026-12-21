#include "m2c.h"

typedef struct Func0200B8ACObj {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func0200B8ACObj;

s32 func_0200b8ac(void *arg0) {
    return ((Func0200B8ACObj *) arg0)->unk_0C;
}
