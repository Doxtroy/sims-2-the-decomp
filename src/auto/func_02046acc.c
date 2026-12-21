/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02046ACCObj {
    s32 *unk_00;
    u16 unk_04;
    s16 unk_06;
} Func02046ACCObj;

M2C_UNK func_02046384(void *, M2C_UNK, M2C_UNK);    /* extern */
void *func_02046880(s32, M2C_UNK, M2C_UNK);         /* extern */

void *func_02046acc(void *arg0, u16 arg1) {
    Func02046ACCObj *obj = arg0;

    obj->unk_00 = NULL;
    obj->unk_04 = arg1;
    obj->unk_06 = 0;
    obj->unk_00 = func_02046880(obj->unk_04 * sizeof(s32), 3, 4);
    func_02046384(obj->unk_00, 0, obj->unk_04 * sizeof(s32));
    return obj;
}
