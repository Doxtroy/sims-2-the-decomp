/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02083190Obj {
    u8 unk_00[0x44];
    s32 unk_44;
} Func02083190Obj;

M2C_UNK func_0204a2c8(void *);                      /* extern */

void func_02083190(void *arg0) {
    Func02083190Obj *obj = arg0;

    func_0204a2c8(obj);
    if (obj->unk_44 > 0) {
        obj->unk_44--;
    }
}
