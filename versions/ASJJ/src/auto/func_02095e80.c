/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK func_020524a8(s32);
M2C_UNK func_020828f4(s32, s32, void *, s32);
M2C_UNK func_02050970(s32);
extern s32 data_0213df5c;
void func_02095e80(u8 *arg0, s32 arg1) {
    u8 *p;
    u8 t;
    s32 tmp;
    s32 base;
    u16 idx;
    p = arg0 + 0x10 + arg1;
    t = *p;
    if (t == 3) {
        idx  = *(u16 *) (*(u8 **) (arg0 + 4) + 0xA);
        base = *(s32 *) &data_0213df5c;
        func_020524a8(*(u8 *) (base + idx * 0x2C + 0x2000 + 0x1fe) + 0x79B);
        return;
    }
    if (t == 7) {
        idx  = *(u16 *) (*(u8 **) (arg0 + 4) + 0xA);
        base = *(s32 *) &data_0213df5c;
        func_020828f4(base + 0x2fac, idx, &tmp, 0);
        func_02050970(tmp);
    }
    func_020524a8(*p + 0x735);
}
