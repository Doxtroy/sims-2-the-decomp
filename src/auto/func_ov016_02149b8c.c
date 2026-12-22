#include "m2c.h"

typedef struct FuncOv01602149B8CObj {
    u8 unk_00[0x26];
    s8 unk_26;
} FuncOv01602149B8CObj;

void func_ov016_02149b8c(void *arg0) {
    FuncOv01602149B8CObj *obj = arg0;

    obj->unk_26 = -1;
}
