#include "globals.h"
#include "m2c.h"

typedef struct Func02088240Entry {
    u8 unk_00[0xE];
    u16 unk_0E;
} Func02088240Entry;

u16 func_02088240(s32 arg0) {
    Func02088240Entry **table = (Func02088240Entry **) &data_021332e0;

    return table[arg0]->unk_0E;
}
