/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ECF20Obj Func020ECF20Obj;

typedef struct Func020ECF20VTable {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void (*unk_04)(Func020ECF20Obj *self, s32 arg1);
} Func020ECF20VTable;

struct Func020ECF20Obj {
    /* 0x00 */ Func020ECF20VTable *vtable;
};

void func_020ecf20(void **arg0, s32 arg1) {
    Func020ECF20Obj *obj = (Func020ECF20Obj *) arg0;

    obj->vtable->unk_04(obj, arg1);
}
