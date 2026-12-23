/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func02053384Vtbl {
    u8 unk_00[0xC];
    void (*unk_0C)(void **, M2C_UNK **);
} Func02053384Vtbl;

M2C_UNK func_02046844(M2C_UNK **);                  /* extern */

M2C_UNK **func_02053384(M2C_UNK **arg0) {
    *arg0 = &data_02131a24;
    ((Func02053384Vtbl *) data_0213e3d4)->unk_0C(&data_0213e3d4, arg0);
    func_02046844(arg0);
    return arg0;
}
