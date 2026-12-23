/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020940DCState {
    u8 unk_000[0x300];
    u8 unk_300;
} Func020940DCState;

typedef struct Func020940DCObj {
    u8 unk_00[0x24];
    Func020940DCState *unk_24;
} Func020940DCObj;

typedef struct Func020940DCEntry {
    u8 unk_00[0x12];
} Func020940DCEntry;

M2C_UNK *func_020940dc(void *arg0) {
    Func020940DCObj *obj = arg0;
    u8 flags;

    flags = obj->unk_24->unk_300;
    if (!(flags & 1)) {
        return &data_02124790;
    }
    return (M2C_UNK *) ((Func020940DCEntry *) &data_02124790 + ((flags >> 3) + 1));
}
