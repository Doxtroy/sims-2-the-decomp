/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02018af0(void *, M2C_UNK, void *, M2C_UNK); /* extern */
s32 func_0208b640();                                /* extern */
M2C_UNK func_020d54a8(M2C_UNK);                     /* extern */
extern void *data_0213df5c;
extern void *data_0213e0a8;
extern s32 data_027e0000;

s32 func_02099244(void *arg0, s32 arg1) {
    if (M2C_FIELD((arg0 + arg1), u8 *, 0x10) == 0x18) {
        if (((s32) M2C_FIELD(data_0213df5c, s32 *, 0x2f68) >= 1) &&
            (M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x134) == NULL)) {
            func_020d54a8(0xFC);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            M2C_FIELD(M2C_FIELD(data_0213e0a8, void **, 0xF8), void **, 0x134) = (void *) M2C_FIELD(arg0, void **, 4);
            M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x134) = (void *) M2C_FIELD(data_0213e0a8, void **, 0xF8);
            func_02018af0(M2C_FIELD(arg0, void **, 4) + 0x128, 0xA, M2C_FIELD(data_0213e0a8, void **, 0xF8), 2);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            return 6;
        }
        return 0;
    }
    return func_0208b640(arg0, arg1);
}
