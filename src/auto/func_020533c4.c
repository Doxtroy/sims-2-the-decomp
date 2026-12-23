/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020533c4Vtbl {
    u8 unk_00[0xC];
    void (*unk_0C)(void **, M2C_UNK **);
} Func020533c4Vtbl;

M2C_UNK **func_020533c4(M2C_UNK **arg0) {
    *arg0 = &data_02131a24;
    ((Func020533c4Vtbl *) data_0213e3d4)->unk_0C(&data_0213e3d4, arg0);
    return arg0;
}
