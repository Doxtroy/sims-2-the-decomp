/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02045EE8Node {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ struct Func02045EE8Node *next;
    /* 0x08 */ u8 unk_08[0xC];
} Func02045EE8Node; /* size 0x14 */

typedef struct Func02045EE8Obj {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ Func02045EE8Node *head;
    /* 0x24 */ Func02045EE8Node *tail;
    /* 0x28 */ u16 unk_28;
    /* 0x2A */ u8 unk_2A[8];
    /* 0x32 */ u8 nodeCount;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ Func02045EE8Node *nodes[1]; /* indexed by the second argument, real length unknown */
} Func02045EE8Obj;

s32 func_02045ee8(void *arg0, s32 arg1) {
    Func02045EE8Obj *obj = arg0;
    Func02045EE8Node *prev;
    Func02045EE8Node *node;
    u16 i;

    node         = obj->nodes[arg1];
    obj->head    = node;
    node->unk_00 = 0;
    for (i = 1; i < obj->nodeCount; i++) {
        prev         = node;
        node         = &obj->nodes[arg1][i];
        node->unk_00 = 0;
        prev->next   = node;
    }
    obj->tail = node;
    obj->unk_28 += obj->nodeCount;
    return 1;
}
