/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02019684Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    s8 unk_14;
} Func02019684Obj;

void func_02018ad0(void *);
void func_02018aa0(void *, s32);

void *func_02019684(void *arg0) {
    Func02019684Obj *obj = arg0;

    func_02018ad0(obj);
    func_02018aa0(obj, 0x1E);
    obj->unk_10 = 0;
    obj->unk_14 = 0;
    return obj;
}
