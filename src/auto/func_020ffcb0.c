#include "m2c.h"

typedef struct Func020ffcb0Node {
    struct Func020ffcb0Node *unk_00;
    struct Func020ffcb0Node *unk_04;
} Func020ffcb0Node;

void func_020ffcb0(Func020ffcb0Node *arg0, Func020ffcb0Node *arg1) {
    Func020ffcb0Node *temp_r2;
    Func020ffcb0Node *temp_r3;
    Func020ffcb0Node *var_r1;
    Func020ffcb0Node *var_r2;

    var_r1  = arg1;
    temp_r3 = arg0->unk_00;
    temp_r2 = arg0->unk_04;
    if (temp_r3 != NULL) {
        temp_r3->unk_04 = temp_r2;
    }
    if (temp_r2 != NULL) {
        temp_r2->unk_00 = temp_r3;
    }
    var_r2 = var_r1->unk_04;
    if (var_r2 != NULL) {
        do {
            var_r1 = var_r2;
            var_r2 = var_r2->unk_04;
        } while (var_r2 != NULL);
    }
    var_r1->unk_04 = arg0;
    arg0->unk_00   = var_r1;
    arg0->unk_04   = NULL;
}
