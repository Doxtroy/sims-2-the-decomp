#include "m2c.h"

typedef struct Func0209E574Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u8 unk_0C[0x84];
    s32 unk_90;
} Func0209E574Obj;

M2C_UNK func_0209d3f8(s32, u16);                    /* extern */

void func_0209e574(void *arg0) {
    Func0209E574Obj *obj = arg0;

    func_0209d3f8(obj->unk_90, obj->unk_0A);
}
