/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020272e4Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    s32 unk_14;
} Func020272e4Obj;

void func_02018ad0(void *);
void func_02018aa0(void *, s32);

void *func_020272e4(void *arg0) {
    Func020272e4Obj *obj = arg0;

    func_02018ad0(obj);
    func_02018aa0(obj, 0xD);
    obj->unk_10 = 0;
    obj->unk_14 = 0;
    return obj;
}
