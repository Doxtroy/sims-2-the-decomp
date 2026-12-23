/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02039944Obj {
    u8 unk_00[4];
    void *unk_04;
} Func02039944Obj;

void func_02011090(void *, s32, s32, s32, s32);

void func_02039944(void *arg0) {
    Func02039944Obj *obj = arg0;

    func_02011090(obj->unk_04, 0x48, 0, 1, 0);
}
