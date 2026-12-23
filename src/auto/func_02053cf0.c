/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02053cf0Entry {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func02053cf0Entry;

typedef struct Func02053cf0Table {
    Func02053cf0Entry *unk_00[0x20];
    u8 unk_80;
} Func02053cf0Table;

void func_02053cf0(s32 *arg0, void *arg1, u32 arg2) {
    Func02053cf0Table *table = arg1;

    if (arg2 < table->unk_80) {
        *arg0 = table->unk_00[arg2]->unk_0C;
        return;
    }
    *arg0 = -0x1000;
}
