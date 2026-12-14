/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK func_020e3bac(s32);                         /* extern */
s32 func_020e3c4c();                                /* extern */

typedef struct Func020de85cObj {
    u8 unk_000[0x290];
    s32 unk_290;
} Func020de85cObj;

void func_020de85c(Func020de85cObj *arg0, s32 arg1) {
    arg0->unk_290 = arg0->unk_290 + (arg1 + func_020e3c4c());
    func_020e3bac(arg1);
}
