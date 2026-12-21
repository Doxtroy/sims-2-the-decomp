/* compiler: 1.2/sp2p3 -O4,s */
#include "m2c.h"

typedef struct VObj VObj;
typedef struct {
    u8 unk_00[0x1C];
    u8 *(*get)(VObj *);
} VTbl;
struct VObj {
    VTbl *vt;
};
struct List {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual s32 f6(void *);
};
typedef struct {
    u8 unk_00[0x130];
    VObj *obj;
} Ent;
typedef struct Node {
    Ent *ent;
    s32 state;
    s32 next_state;
} Node;
typedef struct Link {
    Node *node;
    struct Link *next;
} Link;

extern "C" void *func_0204561c(void *);
extern "C" void func_02067698(void *, u16, u16);
extern "C" void func_0206a288(void *);
extern "C" void func_0206a448(void *);
extern "C" Node *func_0206addc(void *, s32);
extern "C" u8 *data_02139fa4;

extern "C" void func_0206b118(u8 *arg0, u32 arg1, s32 arg2) {
    s32 i;
    s32 k;
    Node *n;
    Link *l;
    List *list;
    VObj *o;
    u8 *r;

    switch (arg1) {
        case 1:
            (*(u8 **) (arg0 + 0x6C + arg2 * 4))[0x94] = 1;
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                (*(u8 **) (arg0 + 0x6C + i * 4))[0x94] = 1;
            }
            arg0[0x84]                              = 0;
            *(s32 *) (*(u8 **) (arg0 + 0xC) + 0x6C) = 2;
            break;
        case 3:
            k                         = ((List *) (arg0 + 0x298))->f6(*(void **) (arg0 + 0x300));
            n                         = *(Node **) (arg0 + 0x300);
            n->state                  = 2;
            n->next_state             = 6;
            *(Node **) (arg0 + 0x300) = func_0206addc(arg0, k);
            break;
        case 4:
            *(s32 *) (*(u8 **) (arg0 + 0xC) + 0x6C) = 0;

            if (*(s32 *) (data_02139fa4 + 8) == 0) {
                n = *(Node **) (arg0 + 0x300);
                if (n == NULL || (o = n->ent->obj) == NULL || n->state == 2) {
                    func_02067698(*(void **) (arg0 + 0xC), 0xFFFF, 0xFFFF);
                } else {
                    r = o->vt->get(o);
                    func_02067698(*(void **) (arg0 + 0xC), *(u16 *) (r + 0xA), *(u16 *) (r + 0xC));
                }
                func_0206a288(arg0);
                func_0206a448(arg0);
            } else {
                arg0[0x31D] = 1;
            }
            break;
        case 5:
            l = (Link *) func_0204561c(arg0 + 0x298);
            if (l != NULL) {
                do {
                    n = l->node;
                    if (n != *(Node **) (arg0 + 0x300)) {
                        n->state      = 2;
                        n->next_state = 6;
                    }
                    l = l->next;
                } while (l != NULL);
            }
            *(s32 *) (*(u8 **) (arg0 + 0xC) + 0x6C) = 1;

            if (*(s32 *) (data_02139fa4 + 8) == 0) {
                n = *(Node **) (arg0 + 0x300);
                if (n == NULL || (o = n->ent->obj) == NULL || n->state == 2) {
                    func_02067698(*(void **) (arg0 + 0xC), 0xFFFF, 0xFFFF);
                } else {
                    r = o->vt->get(o);
                    func_02067698(*(void **) (arg0 + 0xC), *(u16 *) (r + 0xA), *(u16 *) (r + 0xC));
                }
                func_0206a288(arg0);
                func_0206a448(arg0);
            } else {
                arg0[0x31D] = 1;
            }
            break;
        case 6:
            *(s32 *) (*(u8 **) (arg0 + 0xC) + 0x6C) = 2;
            break;
    }
    arg0[0x311] = *(s32 *) (*(u8 **) (arg0 + 0xC) + 0x6C) == 0 ? 1 : 0;
}
