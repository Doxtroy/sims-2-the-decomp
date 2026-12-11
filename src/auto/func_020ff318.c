/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ff318Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
} Func020ff318Obj;

s32 func_020fec78(Func020ff318Obj *, s32);          /* extern */
void func_020fee08(Func020ff318Obj *, s32);         /* extern */
void func_020ff360(void);                           /* extern */
s32 func_020ff404(s32);                             /* extern */

s32 func_020ff318(Func020ff318Obj *arg0) {
    func_020fee08(arg0, func_020fec78(arg0, arg0->unk_10));
    if (func_020ff404(arg0->unk_08) != 0) {
        func_020ff360();
    }
    if (arg0->unk_14 == 0) {
        return 1;
    }
    return 0;
}
