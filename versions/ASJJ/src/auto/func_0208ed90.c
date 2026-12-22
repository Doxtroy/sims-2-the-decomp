/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02050948(u8);                          /* extern */
M2C_UNK func_0208aebc(u16);                         /* extern */
extern void *data_0213df5c;

void func_0208ed90(void *arg0) {
    func_02050948(M2C_FIELD(data_0213df5c, u8 *, 0x44c5));
    func_0208aebc(M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 0xA));
}
