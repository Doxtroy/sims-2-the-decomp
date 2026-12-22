/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Node {
    void *data;
    struct Node *prev;
    struct Node *next;
    struct Node *child;
    struct Node *parent;
} Node;

Node *func_0201878c(Node *n);
Node *func_02018784(Node *n);
Node *func_02018774(Node *n);
Node *func_01ff9394(void *t, Node *root, Node *n);

static inline Node *Next2(void *t, Node *root, Node *n) {
    Node *r;

    if (n == root || n == 0) {
        return 0;
    }
    r = func_0201878c(n);
    if (r == 0) {
        r = func_01ff9394(t, root, func_02018784(n));
    } else if (func_02018774(r) == 0) {
        r = func_01ff9394(t, root, r);
    }
    return r;
}

static inline Node *Next1(void *t, Node *root, Node *n) {
    Node *r;

    if (n == root || n == 0) {
        return 0;
    }
    r = n->next;
    if (r == 0) {
        r = Next2(t, root, n->parent);
    } else if (r->child == 0) {
        r = Next2(t, root, r);
    }
    return r;
}

Node *func_01ff9394(void *t, Node *root, Node *n) {
    Node *r;

    if (n == root || n == 0) {
        return 0;
    }
    r = n->next;
    if (r == 0) {
        return Next1(t, root, n->parent);
    }
    if (r->child == 0) {
        return Next1(t, root, r);
    }
    return r;
}
