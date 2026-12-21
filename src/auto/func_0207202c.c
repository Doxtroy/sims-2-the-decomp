/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0207202cObj {
    u8 unk_00[0x1C];
    u8 unk_1C;
} Func0207202cObj;

M2C_UNK func_0203cc08(M2C_UNK, M2C_UNK);            /* extern */

void func_0207202c(void *arg0) {
    Func0207202cObj *obj = arg0;

    if (obj->unk_1C == 0) {
        return;
    }
    func_0203cc08(1, 0x30);
    obj->unk_1C = 0;
}
