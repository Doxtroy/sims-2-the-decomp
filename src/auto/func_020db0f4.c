#include "m2c.h"
M2C_UNK func_020db788(void *);
M2C_UNK lbl_020db818(void *);
M2C_UNK func_020de890(void *);

typedef struct Func020db0f4Obj {
    u8 unk_00[0x18];
    void (*unk_18)(struct Func020db0f4Obj *, s32);
    u8 unk_1C[0x78];
    void *unk_94;
} Func020db0f4Obj;

void func_020db0f4(u8 *arg0) {
    Func020db0f4Obj *o = (Func020db0f4Obj *) arg0;

    o->unk_18(o, 0);
    func_020db788(o);
    lbl_020db818(o);
    func_020de890(o->unk_94);
}
