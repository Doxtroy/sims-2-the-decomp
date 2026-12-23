#include "m2c.h"

/* The object func_0205251c works on */
typedef struct Func020426D4Groups {
    s32 unk_00;
    void *unk_04;
} Func020426D4Groups;

typedef struct Func020426D4Owner {
    u8 unk_00[0x24];
    Func020426D4Groups unk_24;
} Func020426D4Owner;

typedef struct Func020426D4Obj {
    s32 unk_00;
    Func020426D4Owner *unk_04;
} Func020426D4Obj;

void func_0205251c(Func020426D4Groups *, s32);

void func_020426d4(void *arg0, u8 *arg1) {
    Func020426D4Obj *obj = arg0;

    func_0205251c(&obj->unk_04->unk_24, *arg1);
}
