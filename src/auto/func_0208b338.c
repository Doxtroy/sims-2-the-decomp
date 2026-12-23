/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0208B338Obj {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[4];
} Func0208B338Obj;

M2C_UNK func_02052258(s32);                         /* extern */

void func_0208b338(s32 arg0, s32 arg1) {
    Func0208B338Obj *obj = (Func0208B338Obj *) arg0;

    func_02052258(obj->unk_10[arg1] + 0x735);
}
