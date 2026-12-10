/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0203f514Node {
    s32 unk_00;
    struct Func0203f514Node *unk_04;
} Func0203f514Node;

M2C_UNK func_0203f55c(s32);                         /* extern */
void *func_0204561c();                              /* extern */

void func_0203f514(void) {
    Func0203f514Node *var_r4;

    var_r4 = func_0204561c();
    if (var_r4 == NULL) {
        return;
    }
    do {
        func_0203f55c(var_r4->unk_00);
        var_r4 = var_r4->unk_04;
    } while (var_r4 != NULL);
}
