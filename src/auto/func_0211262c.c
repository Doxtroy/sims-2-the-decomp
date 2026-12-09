/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK func_02046844(M2C_UNK **);                  /* extern */
M2C_UNK func_021126cc();                            /* extern */

M2C_UNK **func_0211262c(M2C_UNK **arg0) {
    *arg0 = &data_02139180;
    func_021126cc();
    func_02046844(arg0);
    return arg0;
}
