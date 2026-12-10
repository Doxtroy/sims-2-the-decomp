/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Func02042e24Obj {
    s32 w0;
    s32 w1;
    u32 lo : 16;
    u32 cnt : 7;
    u32 flag : 1;
    u32 hi : 8;
} Func02042e24Obj;
typedef struct Func02042e24Ref {
    u8 unk_00[0x10];
    Func02042e24Obj *unk_10;
} Func02042e24Ref;
M2C_UNK func_02043230(Func02042e24Ref **, M2C_UNK, s16 *);
s32 func_02042e24(M2C_UNK arg0, s16 arg1, s32 arg2) {
    Func02042e24Ref *sp4;
    s16 sp0;
    Func02042e24Obj *o;
    sp0 = arg1;
    func_02043230(&sp4, arg0, &sp0);
    o = sp4->unk_10;
    if (arg2 != 0) {
        if (o->flag == 0) {
            o->flag = 1;
            o->cnt  = 1;
        } else {
            o->cnt = o->cnt + 1;
        }
    } else {
        if (o->flag == 0) {
            o->cnt = 10;
        }
    }
    return o->w0;
}
