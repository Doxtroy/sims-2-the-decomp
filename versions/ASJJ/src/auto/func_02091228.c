/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02050948(s32);                         /* extern */
M2C_UNK func_0208aebc(u16);                         /* extern */
extern void *data_0213df5c;

void func_02091228(void *arg0) {
    func_02050948(M2C_FIELD(data_0213df5c, s32 *, 0x44d0));
    func_0208aebc(M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 0xA));
}
