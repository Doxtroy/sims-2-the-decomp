#include "globals.h"
#include "m2c.h"

typedef struct Func0208822CEntry {
    u8 unk_00[0x10];
    u16 unk_10;
} Func0208822CEntry;

u16 func_0208822c(s32 arg0) {
    Func0208822CEntry **table = (Func0208822CEntry **) &data_021332e0;

    return table[arg0]->unk_10;
}
