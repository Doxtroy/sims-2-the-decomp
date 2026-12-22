#include "m2c.h"

typedef struct FuncOv0050214AA54Obj {
    u8 unk_00[0x8E];
    s8 unk_8E;
} FuncOv0050214AA54Obj;

void func_ov005_0214aa54(void *arg0) {
    FuncOv0050214AA54Obj *obj = arg0;

    obj->unk_8E = 1;
}
