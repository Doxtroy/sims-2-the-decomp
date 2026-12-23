/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02111a3cObj {
    u8 unk_00[0x8];
    u8 *unk_08;
} Func02111a3cObj;

u8 func_02111a3c(void *arg0) {
    Func02111a3cObj *obj = arg0;
    u32 var_r0;
    u8 *temp_r0;

    temp_r0 = obj->unk_08;
    if (temp_r0 != NULL) {
        var_r0 = *temp_r0 & 0x1F;
    } else {
        var_r0 = 0;
    }
    return var_r0;
}
