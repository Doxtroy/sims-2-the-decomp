/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Func0204345cNode {
    struct Func0204345cNode *left, *right;
    struct Func0204345cNode *parent;
} Func0204345cNode;

static inline Func0204345cNode *Parent(Func0204345cNode *n) {
    return (Func0204345cNode *) ((u32) n->parent & ~1);
}

extern void func_02043c48(Func0204345cNode *, void **), func_02043cc0(Func0204345cNode *, void **);

static inline int Red(Func0204345cNode *n) {
    return ((u32) n->parent & 1) ? 1 : 0;
}

static inline void Black(Func0204345cNode *n) {
    n->parent = (Func0204345cNode *) ((u32) n->parent & ~1);
}

static inline void Paint(Func0204345cNode *n) {
    n->parent = (Func0204345cNode *) ((u32) n->parent | 1);
}

static inline void Next(Func0204345cNode **pn) {
    Func0204345cNode *p = (*pn)->right;
    if (p != NULL) {
        Func0204345cNode *c = p->left;
        while (c != NULL) {
            p = c;
            c = c->left;
        }
        *pn = p;
    } else {
        if (*pn != Parent(*pn)->left) {
            do {
                *pn = Parent(*pn);
            } while (*pn != Parent(*pn)->left);
        }
        *pn = Parent(*pn);
    }
}

void func_0204345c(Func0204345cNode *z, Func0204345cNode *root) {
    Func0204345cNode *x;
    Func0204345cNode *y;
    Func0204345cNode *xp;
    int isLeft;
    int fix;
    Func0204345cNode *p;

    y = z;
    if (z->left != NULL && z->right != NULL) {
        Next(&y);
    }
    x = y->left;
    if (x == NULL) {
        x = y->right;
    }
    xp = Parent(y);
    if (x != NULL) {
        x->parent = (Func0204345cNode *) ((u32) xp | ((u32) x->parent & 1));
    }
    p = Parent(y);
    if (y == p->left) {
        p->left = x;
        isLeft  = 1;
    } else {
        p->right = x;
        isLeft   = 0;
    }
    fix = Red(y) == 0;
    if (y != z) {
        y->parent = (Func0204345cNode *) (((u32) z->parent & ~1) | (*(u32 *) &y->parent & 1));
        p         = Parent(y);
        if (z == p->left) {
            p->left = y;
        } else {
            p->right = y;
        }
        y->left = z->left;
        if (y->left != NULL) {
            y->left->parent = (Func0204345cNode *) ((u32) y | ((u32) y->left->parent & 1));
        } else {
            xp = y;
        }
        y->right = z->right;
        if (y->right != NULL) {
            y->right->parent = (Func0204345cNode *) ((u32) y | ((u32) y->right->parent & 1));
        } else {
            xp = y;
        }
        if (Red(z) != 0) {
            Paint(y);
        } else {
            Black(y);
        }
        if (root == z) {
            root = y;
        }
    } else if (x == NULL && z == root) {
        fix = 0;
    }
    if (fix != 0) {
        while (x != root && (x == NULL || Red(x) == 0)) {
            if (isLeft) {
                Func0204345cNode *w = xp->right;
                if (Red(w) == 1) {
                    Black(w);
                    Paint(xp);
                    func_02043c48(xp, (void **) &root);
                    w = xp->right;
                }
                if ((w->left == NULL || Red(w->left) == 0) && (w->right == NULL || Red(w->right) == 0)) {
                    Paint(w);
                    x      = xp;
                    xp     = Parent(xp);
                    isLeft = x == xp->left;
                } else {
                    if (w->right == NULL || Red(w->right) == 0) {
                        Black(w->left);
                        Paint(w);
                        func_02043cc0(w, (void **) &root);
                        w = xp->right;
                    }
                    if (Red(xp) != 0) {
                        Paint(w);
                    } else {
                        Black(w);
                    }
                    Black(xp);
                    Black(w->right);
                    func_02043c48(xp, (void **) &root);
                    x = root;
                }
            } else {
                Func0204345cNode *w = xp->left;
                if (Red(w) == 1) {
                    Black(w);
                    Paint(xp);
                    func_02043cc0(xp, (void **) &root);
                    w = xp->left;
                }
                if ((w->left == NULL || Red(w->left) == 0) && (w->right == NULL || Red(w->right) == 0)) {
                    Paint(w);
                    x      = xp;
                    xp     = Parent(xp);
                    isLeft = x == xp->left;
                } else {
                    if (w->left == NULL || Red(w->left) == 0) {
                        Black(w->right);
                        Paint(w);
                        func_02043c48(w, (void **) &root);
                        w = xp->left;
                    }
                    if (Red(xp) != 0) {
                        Paint(w);
                    } else {
                        Black(w);
                    }
                    Black(xp);
                    Black(w->left);
                    func_02043cc0(xp, (void **) &root);
                    x = root;
                }
            }
        }
        if (x != NULL) {
            Black(x);
        }
    }
}
