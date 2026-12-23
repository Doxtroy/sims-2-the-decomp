/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0209b358Obj {
    u8 unk_00[0x18];
    s8 unk_18;
} Func0209b358Obj;

void func_0209b2fc(void *);

void *func_0209b358(void *arg0) {
    Func0209b358Obj *obj = (Func0209b358Obj *) arg0;

    func_0209b2fc(obj);
    obj->unk_18 = 1;
    return obj;
}
