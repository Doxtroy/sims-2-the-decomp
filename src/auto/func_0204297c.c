#include "m2c.h"

typedef struct Func0204297CGroups {
    s32 unk_00;
    void *unk_04;
} Func0204297CGroups;

typedef struct Func0204297COwner {
    u8 unk_00[0x24];
    Func0204297CGroups unk_24;
} Func0204297COwner;

typedef struct Func0204297CObj {
    s32 unk_00;
    Func0204297COwner *unk_04;
} Func0204297CObj;

typedef struct Func0204297CCmd {
    u8 unk_00;
    u8 unk_01;
} Func0204297CCmd;

void func_020525a4(Func0204297CGroups *, u8, u8);

void func_0204297c(void *arg0, void *arg1) {
    Func0204297CObj *obj = arg0;
    Func0204297CCmd *cmd = arg1;

    func_020525a4(&obj->unk_04->unk_24, cmd->unk_00, cmd->unk_01);
}
