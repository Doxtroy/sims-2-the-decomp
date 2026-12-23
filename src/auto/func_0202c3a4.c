/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202C3A4Obj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func0202C3A4Obj;

void func_02018aa0(void *, s32);
void func_02018ad0(void *);

void *func_0202c3a4(void *arg0) {
    Func0202C3A4Obj *obj = arg0;

    func_02018ad0(obj);
    func_02018aa0(obj, 0x15);
    obj->unk_10 = 0;
    return obj;
}
