/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func0205334cVtbl {
    u8 unk_00[0xC];
    void (*unk_0C)(void **, M2C_UNK **);
} Func0205334cVtbl;

M2C_UNK **func_0205334c(M2C_UNK **arg0) {
    *arg0 = &data_02131a24;
    ((Func0205334cVtbl *) data_0213e3d4)->unk_0C(&data_0213e3d4, arg0);
    return arg0;
}
