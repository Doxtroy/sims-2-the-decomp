#include "m2c.h"

typedef struct Func020ece7cNode Func020ece7cNode;
struct Func020ece7cNode {
    u8 unk_00[0x8];
    Func020ece7cNode *unk_08;
    Func020ece7cNode *unk_0C;
};

typedef struct Func020ece7cList {
    Func020ece7cNode *unk_00;
    Func020ece7cNode *unk_04;
} Func020ece7cList;

Func020ece7cNode *func_020ece7c(Func020ece7cList *arg0, Func020ece7cNode *arg1, Func020ece7cNode *arg2) {
    Func020ece7cNode *var_r3;

    arg1->unk_08 = arg2;
    if (arg2 != NULL) {
        var_r3       = arg2->unk_0C;
        arg2->unk_0C = arg1;
    } else {
        var_r3       = arg0->unk_00;
        arg0->unk_00 = arg1;
    }
    arg1->unk_0C = var_r3;
    if (var_r3 != NULL) {
        var_r3->unk_08 = arg1;
    } else {
        arg0->unk_04 = arg1;
    }
    return arg1;
}
