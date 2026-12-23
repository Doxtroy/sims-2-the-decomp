#include "m2c.h"

/* Element constructor: func_020523fc builds an array of these 8-byte entries. */
typedef struct Func020524F8Entry {
    s32 unk_00;
    u8 *data;
} Func020524F8Entry;

void func_020524f8(void *arg0) {
    Func020524F8Entry *entry = (Func020524F8Entry *) arg0;

    entry->unk_00 = 0;
    entry->data   = NULL;
}
