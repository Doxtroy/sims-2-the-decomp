/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 func_020c43cc();                                /* extern */

s32 func_020c3e28(s32 arg0, s32 arg1) {
    s32 var_r1;

    var_r1 = arg1;
    if (var_r1 < 0) {
        var_r1 = func_020c43cc();
    }
    return (var_r1 * 0x4c) + (arg0 + 0x220);
}
