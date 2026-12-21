#include "m2c.h"

typedef struct Func020ECEACNode {
    u8 unk_00[8];
    struct Func020ECEACNode *unk_08;
    struct Func020ECEACNode *unk_0C;
} Func020ECEACNode;

typedef struct Func020ECEACList {
    Func020ECEACNode *unk_00;
    Func020ECEACNode *unk_04;
} Func020ECEACList;

void *func_020eceac(void *arg0, void *arg1) {
    Func020ECEACList *list = (Func020ECEACList *) arg0;
    Func020ECEACNode *node = (Func020ECEACNode *) arg1;
    Func020ECEACNode *prev;
    Func020ECEACNode *next;

    prev = node->unk_08;
    next = node->unk_0C;
    if (prev != NULL) {
        prev->unk_0C = next;
    } else {
        list->unk_00 = next;
    }
    if (next != NULL) {
        next->unk_08 = prev;
    } else {
        list->unk_04 = prev;
    }
    return prev;
}
