/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020562ACChild Func020562ACChild;

typedef struct Func020562ACChildVtable {
    void (*unk_00)(Func020562ACChild *);
    void (*unk_04)(Func020562ACChild *);
} Func020562ACChildVtable;

struct Func020562ACChild {
    Func020562ACChildVtable *unk_00;
};

typedef struct Func020562ACObj {
    M2C_UNK *unk_00;
    s32 unk_04;
    Func020562ACChild *unk_08;
} Func020562ACObj;

void *func_020562ac(void *arg0) {
    Func020562ACObj *obj = arg0;
    Func020562ACChild *child;

    obj->unk_00 = &data_02131c28;
    child       = obj->unk_08;
    if (child != NULL) {
        child->unk_00->unk_04(child);
    }
    return obj;
}
