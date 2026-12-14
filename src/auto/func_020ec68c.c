/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func020ec68cNode {
    u8 unk_00[0xC];
    u8 unk_0C[0xC];
    u32 unk_18;
    u32 unk_1C;
} Func020ec68cNode;

extern void *func_020ec4f4(void *, void *);
void *func_020ec68c(void *arg0, u32 arg1) {
    Func020ec68cNode *p;
    void *r;
    p = func_020ec4f4(arg0, NULL);
    while (p != NULL) {
        if ((p->unk_18 <= arg1) && (arg1 < p->unk_1C)) {
            r = func_020ec68c(p->unk_0C, arg1);
            if (r == NULL) {
                r = p;
            }
            return r;
        }
        p = func_020ec4f4(arg0, p);
    }
    return NULL;
}
