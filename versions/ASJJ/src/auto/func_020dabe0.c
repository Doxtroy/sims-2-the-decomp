#include "m2c.h"
M2C_UNK func_020db274(void *);
M2C_UNK lbl_020db304(void *);
M2C_UNK func_020de37c(void *);

typedef struct Func020db0f4Obj {
    u8 unk_00[0x18];
    void (*unk_18)(struct Func020db0f4Obj *, s32);
    u8 unk_1C[0x78];
    void *unk_94;
} Func020db0f4Obj;

void func_020dabe0(u8 *arg0) {
    Func020db0f4Obj *o = (Func020db0f4Obj *) arg0;

    o->unk_18(o, 0);
    func_020db274(o);
    lbl_020db304(o);
    func_020de37c(o->unk_94);
}
