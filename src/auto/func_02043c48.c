/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02043c48Node {
    struct Func02043c48Node *left;
    struct Func02043c48Node *right;
    u32 parent;
} Func02043c48Node;

void func_02043c48(void *arg0, void **arg1) {
    Func02043c48Node *x = arg0;
    Func02043c48Node *y;
    Func02043c48Node *c;
    Func02043c48Node *p;

    y = x->right;
    if (*arg1 == x) {
        *arg1 = y;
    }
    x->right = y->left;
    c        = y->left;
    if (c != NULL) {
        c->parent = (u32) x | (c->parent & 1);
    }
    y->parent = (x->parent & ~1) | (y->parent & 1);
    p         = (Func02043c48Node *) (x->parent & ~1);
    if (x == p->left) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->left   = x;
    x->parent = (u32) y | (x->parent & 1);
}
