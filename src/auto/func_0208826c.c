#include "globals.h"
#include "m2c.h"

typedef struct Func0208826CEntry {
    u8 unk_00[0x4];
    u16 unk_04;
} Func0208826CEntry;

u16 func_0208826c(s32 arg0) {
    Func0208826CEntry **table = (Func0208826CEntry **) &data_021332e0;

    return table[arg0]->unk_04;
}
