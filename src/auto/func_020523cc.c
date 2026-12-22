#include "m2c.h"

/* Element constructor: func_02052720 builds an array of these 8-byte entries. */
typedef struct Func020523CCEntry {
    u8 *name;
    u8 *data;
} Func020523CCEntry;

void func_020523cc(void *arg0) {
    Func020523CCEntry *entry = (Func020523CCEntry *) arg0;

    entry->name = NULL;
    entry->data = NULL;
}
