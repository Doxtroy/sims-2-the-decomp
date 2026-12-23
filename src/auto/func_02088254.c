#include "globals.h"
#include "m2c.h"

typedef struct Func02088254Entry {
    u8 unk_00[6];
    u16 unk_06[4];
} Func02088254Entry;

u16 func_02088254(s32 arg0, s32 arg1) {
    Func02088254Entry **table = (Func02088254Entry **) &data_021332e0;

    return table[arg0]->unk_06[arg1];
}
