/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct Node {
    u8 pad0[0xc];
    struct Node *parent;
    u8 pad10[2];
    u8 flags;
} Node;

typedef struct {
    u8 pad0[4];
    Node **head;
} Tree;

Node **func_01ff9620(Tree *t, Node **b, Node **it, Node *p);
Node *func_020187a4(Node **it);
void func_020187ac(Node *n, s32 v);
void func_01ffac40(Tree *t, Node *parent);

void func_01ffac40(Tree *t, Node *parent) {
    Node **i1;
    Node *n1;
    Node **b1;
    Node **i2;
    Node *n2;
    Node **b2;
    Node **i3;
    Node *n3;
    Node **b3;
    Node **i4;
    Node *n4;
    Node **x4;
    Node **b4;
    Node **nx;

    b1 = t->head;
    i1 = b1;
    if (i1 == NULL) {
        return;
    }
    do {
        nx = func_01ff9620(t, b1, i1, parent);
        n1 = *i1;
        i1 = nx;
        if (n1->parent == parent) {
            n1->flags |= 1;
            b2 = t->head;
            i2 = b2;
            if (i2 != NULL) {
                do {
                    nx = func_01ff9620(t, b2, i2, n1);
                    n2 = *i2;
                    i2 = nx;
                    if (n2->parent == n1) {
                        n2->flags |= 1;
                        b3 = t->head;
                        i3 = b3;
                        if (i3 != NULL) {
                            do {
                                nx = func_01ff9620(t, b3, i3, n2);
                                n3 = *i3;
                                i3 = nx;
                                if (n3->parent == n2) {
                                    n3->flags |= 1;
                                    b4 = t->head;
                                    i4 = b4;
                                    if (i4 != NULL) {
                                        do {
                                            x4 = func_01ff9620(t, b4, i4, n3);
                                            n4 = func_020187a4(i4);
                                            if (n4->parent == n3) {
                                                func_020187ac(n4, 1);
                                                func_01ffac40(t, n4);
                                            }
                                            i4 = x4;
                                        } while (x4 != NULL);
                                    }
                                }
                            } while (i3 != NULL);
                        }
                    }
                } while (i2 != NULL);
            }
        }
    } while (i1 != NULL);
}
