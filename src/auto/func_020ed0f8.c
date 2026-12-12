#include "m2c.h"

typedef struct Func020ed0f8Obj {
    s32 unk_00;
    u8 unk_04[0x6];
    u16 unk_0A;
} Func020ed0f8Obj;

s32 func_020ed0f8(Func020ed0f8Obj *arg0) {
    return arg0->unk_00 + (arg0->unk_0A * 0x10);
}
