#include "m2c.h"

typedef struct Func020480DCRec {
    s32 unk_00;
    u8 unk_04[0x1C];
} Func020480DCRec;

typedef struct Func020480DCObj {
    u8 unk_00[0xDF0];
    Func020480DCRec unk_DF0[2];
} Func020480DCObj;

s32 func_020480dc(s32 arg0, s32 arg1) {
    Func020480DCObj *obj = (Func020480DCObj *) arg0;

    return obj->unk_DF0[arg1].unk_00;
}
