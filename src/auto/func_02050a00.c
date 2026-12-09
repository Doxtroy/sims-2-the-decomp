/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

void func_02050a00(u8 *arg0) {
    u8 *var_r0;
    u8 *var_r2;

    var_r0 = arg0;
    var_r2 = &data_0213dd88;
    if ((var_r0 != NULL) && (*var_r0 != 0)) {
        do {
            *var_r2 = *var_r0;
            var_r2 += 1;
            var_r0 += 1;
        } while (*var_r0 != 0);
    }
    *var_r2 = 0;
}
