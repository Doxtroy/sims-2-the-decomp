/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func02107FFCFuncs {
    u8 unk_00[4];
    void (*unk_04)(s32, s32);
} Func02107FFCFuncs;

typedef struct Func02107FFCTable {
    u8 unk_00[8];
    Func02107FFCFuncs *unk_08;
} Func02107FFCTable;

void func_02107ffc(s32 arg0, s32 arg1) {
    ((Func02107FFCTable *) &data_02138e68)->unk_08->unk_04(arg0, arg1);
}
