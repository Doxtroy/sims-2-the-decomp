/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Node {
    void *data;
    struct Node *prev;
    struct Node *next;
    struct Node *child;
    struct Node *parent;
} Node;

Node *func_02018784(Node *n);
Node *func_0201877c(Node *n);
u16 func_01ff8e0c(void *t, Node *n);

static inline u16 Count2(void *t, Node *n) {
    u16 count = 0;

    if (n == 0) {
        return 0;
    }
    if (func_02018784(n) != 0) {
        count += func_01ff8e0c(t, func_02018784(n));
    }
    if (func_0201877c(n) != 0) {
        count += func_01ff8e0c(t, func_0201877c(n));
    }
    return count + 1;
}

static inline u16 Count1(void *t, Node *n) {
    u16 count = 0;

    if (n == 0) {
        return 0;
    }
    if (n->prev != 0) {
        count += Count2(t, n->prev);
    }
    if (n->child != 0) {
        count += Count2(t, n->child);
    }
    return count + 1;
}

u16 func_01ff8e0c(void *t, Node *n) {
    u16 count = 0;

    if (n == 0) {
        return 0;
    }
    if (n->prev != 0) {
        count += Count1(t, n->prev);
    }
    if (n->child != 0) {
        count += Count1(t, n->child);
    }
    return count + 1;
}
