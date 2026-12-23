/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern u8 data_0213d7e8;

void func_02050a34(u8 *arg0) {
    u8 *var_r0;
    u8 *var_r2;

    var_r0 = arg0;
    var_r2 = &data_0213d7e8;
    if ((var_r0 != NULL) && (*var_r0 != 0)) {
        do {
            if (*var_r0 >= 0xF0) {  // first byte of a two-byte character
                *var_r2++ = *var_r0++;
            }
            *var_r2 = *var_r0;
            var_r2 += 1;
            var_r0 += 1;
        } while (*var_r0 != 0);
    }
    *var_r2 = 0;
}
