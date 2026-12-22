/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_020467cc(M2C_UNK **);                  /* extern */
M2C_UNK func_02112590();                            /* extern */
extern M2C_UNK data_02139040;

M2C_UNK **func_021124f0(M2C_UNK **arg0) {
    *arg0 = &data_02139040;
    func_02112590();
    func_020467cc(arg0);
    return arg0;
}
