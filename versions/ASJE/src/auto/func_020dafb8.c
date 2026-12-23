#include "m2c.h"
M2C_UNK func_020db64c(void *);
M2C_UNK lbl_020db6dc(void *);
M2C_UNK func_020de754(void *);

typedef struct Func020db0f4Obj {
    u8 unk_00[0x18];
    void (*unk_18)(struct Func020db0f4Obj *, s32);
    u8 unk_1C[0x78];
    void *unk_94;
} Func020db0f4Obj;

void func_020dafb8(u8 *arg0) {
    Func020db0f4Obj *o = (Func020db0f4Obj *) arg0;

    o->unk_18(o, 0);
    func_020db64c(o);
    lbl_020db6dc(o);
    func_020de754(o->unk_94);
}
