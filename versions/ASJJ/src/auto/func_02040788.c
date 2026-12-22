#include "m2c.h"

M2C_UNK func_0208439c(s32);                         /* extern */
extern void *data_0213df5c;
extern void *data_0213e0a8;

void func_02040788(s32 arg0, u8 *arg1) {
    M2C_FIELD(data_0213df5c, u8 *, 0x4658) = (u8) *arg1;
    func_0208439c(M2C_FIELD(data_0213e0a8, s32 *, 0xFC));
}
