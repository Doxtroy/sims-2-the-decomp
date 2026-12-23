/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0204D168Obj {
    u8 unk_00[0x10];
    s32 unk_10; /* hours */
    s32 unk_14; /* minutes */
    s32 unk_18; /* seconds */
} Func0204D168Obj;

M2C_UNK func_0204ce0c(void *, u8, u8, u8, s32, s32); /* extern */

/* Formats the object's current time with func_0204ce0c (arg1: output buffer, arg2: format string id). */
void func_0204d168(void *arg0, s32 arg1, s32 arg2) {
    Func0204D168Obj *obj = (Func0204D168Obj *) arg0;

    func_0204ce0c(obj, (u8) obj->unk_10, (u8) obj->unk_14, (u8) obj->unk_18, arg1, arg2);
}
