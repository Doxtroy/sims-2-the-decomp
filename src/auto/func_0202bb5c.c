/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202bb5cObj {
    u8 unk_00[4];
    s32 unk_04;
} Func0202bb5cObj;

M2C_UNK func_02011090(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */

void func_0202bb5c(void *arg0) {
    Func0202bb5cObj *obj = arg0;

    func_02011090(obj->unk_04, 0, 1, 1, 0);
    func_02011090(obj->unk_04, 0xC8, 1, 1, 0);
}
