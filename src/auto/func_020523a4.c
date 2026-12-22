#include "m2c.h"

/* Element constructor: func_020528c0 builds an array of these 8-byte entries. */
typedef struct Func020523A4Entry {
    u8 *data;
    u8 kind;
} Func020523A4Entry;

void func_020523a4(void *arg0) {
    Func020523A4Entry *entry = (Func020523A4Entry *) arg0;

    entry->data = NULL;
    entry->kind = 0;
}
