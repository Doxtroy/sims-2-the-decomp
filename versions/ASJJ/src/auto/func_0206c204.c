/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 func_0206673c(s32);                             /* extern */
M2C_UNK func_0206ca38(s32);                         /* extern */
extern s32 data_0213df5c;

void func_0206c204(void *arg0) {
    if (func_0206673c(M2C_FIELD((data_0213df5c + (M2C_FIELD(arg0, u16 *, 0xA) * 4)), s32 *, 0x4678)) == 0) {
        return;
    }
    func_0206ca38(M2C_FIELD(arg0, s32 *, 0x90));
}
