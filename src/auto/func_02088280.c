#include "globals.h"
#include "m2c.h"

typedef struct Func02088280Entry {
    u16 unk_00;
} Func02088280Entry;

u16 func_02088280(s32 arg0) {
    Func02088280Entry **table = (Func02088280Entry **) &data_021332e0;

    return table[arg0]->unk_00;
}
