#include "m2c.h"

/* Element constructor: func_020528c0 builds an array of these 8-byte groups. */
typedef struct Func0205250CGroup {
    void *entries;
    u16 unk_04;
    u16 count;
} Func0205250CGroup;

void func_0205250c(void *arg0) {
    Func0205250CGroup *group = (Func0205250CGroup *) arg0;

    group->entries = NULL;
    group->count   = 0;
}
