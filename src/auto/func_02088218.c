#include "globals.h"
#include "m2c.h"

typedef struct Func02088218Entry {
    u8 unk_00[0x12];
    u16 unk_12;
} Func02088218Entry;

u16 func_02088218(s32 arg0) {
    Func02088218Entry **table = (Func02088218Entry **) &data_021332e0;

    return table[arg0]->unk_12;
}
