/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_020467a4();                         /* extern */
M2C_UNK func_02111e5c();        /* extern */

void func_02111d9c(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    if (arg0 == NULL) {
        return;
    }
    if (arg3 != 0) {
        func_02111e5c(arg0, M2C_FIELD(arg0, s32 *, -4), arg1);
    }
    func_020467a4(arg0 - arg2);
}
