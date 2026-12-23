#include "m2c.h"

/* Element constructor: func_020528c0 builds an array of these 8-byte entries. */
typedef struct Func020523B8Entry {
    u8 *data;
    u8 kind;
} Func020523B8Entry;

void func_020523b8(void *arg0) {
    Func020523B8Entry *entry = (Func020523B8Entry *) arg0;

    entry->data = NULL;
    entry->kind = 0;
}
