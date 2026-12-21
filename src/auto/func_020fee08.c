/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fee08Obj {
    u8 unk_00[0xC];
    s32 unk_0C;
    u8 unk_10[0x4];
    s32 unk_14;
    u8 unk_18[0x4];
} Func020fee08Obj;

void func_020fa2a0(void *);                         /* extern */
s32 func_020fbea0(void);                            /* extern */
void func_020fbeb4(s32);                            /* extern */
void func_020ffcf8(Func020fee08Obj *);              /* extern */

void func_020fee08(Func020fee08Obj *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = func_020fbea0();
    func_020ffcf8(arg0);
    arg0->unk_0C = arg0->unk_0C & ~0x4F;
    arg0->unk_14 = arg1;
    func_020fa2a0(arg0->unk_18);
    func_020fbeb4(temp_r4);
}
