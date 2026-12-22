/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_0204450c(s32);                         /* extern */
M2C_UNK func_02046830(s32);                         /* extern */
M2C_UNK func_02046858(void *);                      /* extern */
extern void *data_0213df5c;
extern s32 data_0213f444;
extern void *data_0213f448;
extern s32 data_0213f44c;

void func_020b3be8(void) {
    M2C_FIELD(data_0213df5c, s32 *, 0x4694) = (s32) M2C_FIELD(data_0213f448, s32 *, 0x4C);
    func_02046858(data_0213f448);
    data_0213f448 = NULL;
    func_02046830(data_0213f44c);
    data_0213f44c = 0;
    func_02046830(data_0213f444);
    data_0213f444 = 0;
    func_0204450c(0x1E25);
}
