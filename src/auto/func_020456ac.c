/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020456acNode {
    s32 unk_00;
    struct Func020456acNode *unk_04;
    struct Func020456acNode *unk_08;
} Func020456acNode;

typedef struct Func020456acList {
    u8 unk_00[0x4];
    Func020456acNode *unk_04;
    Func020456acNode *unk_08;
    u8 unk_0C[0x14];
    Func020456acNode *unk_20;
    Func020456acNode *unk_24;
} Func020456acList;

void func_020456ac(Func020456acList *list, Func020456acNode *node) {
    Func020456acNode *tail;
    Func020456acNode *prev;
    Func020456acNode *next;

    if (node == NULL) {
        return;
    }
    prev = node->unk_08;
    if (prev != NULL) {
        prev->unk_04 = node->unk_04;
    }
    next = node->unk_04;
    if (next != NULL) {
        next->unk_08 = node->unk_08;
    }
    if (node == list->unk_04) {
        list->unk_04 = node->unk_04;
    }
    if (node == list->unk_08) {
        list->unk_08 = node->unk_08;
    }
    tail = list->unk_24;
    if (tail != NULL) {
        tail->unk_04 = node;
        node->unk_08 = list->unk_24;
        list->unk_24 = node;
    } else {
        list->unk_20 = node;
        list->unk_24 = list->unk_20;
    }
    node->unk_00 = 0;
    node->unk_04 = NULL;
}
