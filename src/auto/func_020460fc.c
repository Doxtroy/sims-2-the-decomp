/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020460FCVtable {
    u8 unk_00[0x38];
    M2C_UNK (*unk_38)(void **, M2C_UNK, M2C_UNK);
} Func020460FCVtable;

void func_020460fc(void **arg0, M2C_UNK arg1) {
    Func020460FCVtable *vtable = *arg0;

    vtable->unk_38(arg0, arg1, 0);
}
