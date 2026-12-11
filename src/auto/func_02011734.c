/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02011734Obj {
    u8 unk_000[0xA];
    u16 unk_00A;
    u16 unk_00C;
    u8 unk_00E[0x126];
    struct Func02011734Obj *unk_134;
    u8 unk_138[0xD4];
    u8 unk_20C;
} Func02011734Obj;

void func_01ffae48(M2C_UNK);
void func_02010d8c(M2C_UNK);
void func_020112b0(M2C_UNK);
void func_020150f4(M2C_UNK);
void func_020b96f8(M2C_UNK);

void func_02011734(s32 arg0) {
    Func02011734Obj *obj = (Func02011734Obj *) arg0;
    u16 temp_r0;
    Func02011734Obj *temp_r0_2;

    if (obj->unk_20C != 0) {
        func_01ffae48(arg0 + 0xE0);
    }
    func_020150f4(arg0);
    func_020b96f8(arg0 + 0x14C);
    func_02010d8c(arg0);
    if ((obj->unk_00C == 0xB) &&
        ((temp_r0 = obj->unk_00A, (temp_r0 == 2)) || (((u32) temp_r0 >= 0x11U) && ((u32) temp_r0 <= 0x16U)))) {
        func_020112b0(arg0);
    }
    temp_r0_2 = obj->unk_134;
    if (temp_r0_2 == NULL) {
        return;
    }
    if (temp_r0_2->unk_134 == obj) {
        return;
    }
    if (obj->unk_00C != 2) {
        obj->unk_134 = NULL;
    }
}
