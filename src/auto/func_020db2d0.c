/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK func_020db7e0();                            /* extern */

typedef struct Func020DB2D0Obj {
    u8 unk_00[0xA8];
    s32 unk_A8;
} Func020DB2D0Obj;

s32 func_020db2d0(void *arg0) {
    Func020DB2D0Obj *obj = arg0;

    if (obj->unk_A8 == 0) {
        obj->unk_A8 = 1;
        func_020db7e0();
    }
    return 0;
}
