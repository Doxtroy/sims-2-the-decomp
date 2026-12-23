/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0209ba0cObj {
    u8 unk_00[0x18];
    s8 unk_18;
} Func0209ba0cObj;

void func_0209b2fc(void *);

void *func_0209ba0c(void *arg0) {
    Func0209ba0cObj *obj = (Func0209ba0cObj *) arg0;

    func_0209b2fc(obj);
    obj->unk_18 = 0;
    return obj;
}
