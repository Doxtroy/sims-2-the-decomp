#include "m2c.h"

typedef struct FuncOv009_0214AD64Obj {
    u8 unk_00[0x18];
    s32 unk_18;
} FuncOv009_0214AD64Obj;

void func_ov009_0214ad64(void *arg0, s32 arg1) {
    FuncOv009_0214AD64Obj *obj = (FuncOv009_0214AD64Obj *) arg0;

    obj->unk_18 = arg1;
}
