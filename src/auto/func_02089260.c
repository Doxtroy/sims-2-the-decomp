/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02089260Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02089260Obj;

void *func_02016688(void *, s16, s32);

void func_02089260(void *arg0) {
    Func02089260Obj *obj = (Func02089260Obj *) arg0;

    func_02016688(obj, 0x166B, 0);
    obj->unk_04 |= 0x10;
}
