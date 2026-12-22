/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0204536CNode {
    u8 unk_00[4];
    s32 unk_04;
    s32 unk_08;
} Func0204536CNode;

typedef struct Func0204536CList {
    u8 unk_00[4];
    void *unk_04;
    void *unk_08;
} Func0204536CList;

s32 func_0204536c(void *arg0, void *arg1) {
    Func0204536CList *list = arg0;
    Func0204536CNode *node = arg1;
    s32 var_ip;

    if (list->unk_04 == NULL) {
        var_ip = 1;
    } else {
        var_ip = 0;
    }
    if (var_ip != 0) {
        list->unk_08 = arg1;
        list->unk_04 = list->unk_08;
        node->unk_04 = 0;
        node->unk_08 = 0;
    }
    return var_ip;
}
