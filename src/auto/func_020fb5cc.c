#include "m2c.h"

typedef struct Func020FB5CCNode {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void **unk_04;
} Func020FB5CCNode;

void *func_020fb5cc(void **arg0, void *arg1) {
    Func020FB5CCNode *node = arg1;

    node->unk_04 = arg0;
    node->unk_00 = NULL;
    if (arg0 != NULL) {
        *arg0 = node;
    }
    return node;
}
