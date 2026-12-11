/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"
typedef struct Func0204319cNode {
    u8 unk_00[0xc];
    u16 key;
} Func0204319cNode;
typedef struct Func0204319cKV {
    u16 key;
    s32 val;
} Func0204319cKV;
s32 func_020433e8(void *, u16 *, Func0204319cNode **, u8 *, u8 *);
u8 *func_02043934(void *, s32, u8, u8, Func0204319cKV *);
u8 *func_0204319c(void *m, u16 *key) {
    u8 b4;
    u8 b5;
    Func0204319cNode *node;
    Func0204319cKV kv;
    s32 r = func_020433e8(m, key, &node, &b4, &b5);
    if (node == NULL || node->key < *key) {
        kv.key = *key;
        kv.val = data_02131764;
        return func_02043934(m, r, b4, b5, &kv) + 0xc;
    }
    return (u8 *) node + 0xc;
}
