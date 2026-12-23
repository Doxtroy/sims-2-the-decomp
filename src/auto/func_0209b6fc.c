/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func0209B6FCObj {
    u8 unk_00[0x68];
    u8 unk_68;
} Func0209B6FCObj;

void func_0209b648(M2C_UNK);

void func_0209b6fc(s32 arg0) {
    Func0209B6FCObj *obj = (Func0209B6FCObj *) arg0;

    if (obj->unk_68 != 0) {
        func_0209b648(arg0);
    }
    obj->unk_68 = 1;
}
