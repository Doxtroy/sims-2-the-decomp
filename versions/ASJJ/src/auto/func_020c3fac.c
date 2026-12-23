/* compiler: 1.2/sp2p3 */
#include "m2c.h"

u16 func_020c6bb4();
void func_020c3af4(void *, s32);
void func_020c3b2c(void *);
u16 func_020c43cc(s32);
s32 func_020c3b90(void *);

extern u8 data_0213d290;
extern u8 data_0213d2b4;
extern void *data_0213df5c;
extern u16 data_0213fc84;

s32 func_020c3fac(void) {
    u8 *p;
    u8 *q;
    u16 temp_r6;
    s32 var_r7;
    s32 temp;
    u16 idx;

    p = *(u8 **) ((u8 *) data_0213df5c + 0x47a4);
    if (p != NULL) {
        q                   = p + 0x420;
        *(u16 *) (q + 0x2c) = func_020c6bb4();
        func_020c3af4(q + 0x14, *(s32 *) ((u8 *) &data_0213d290 + 0xA4) * 0x30 + (s32) &data_0213d2b4);
        func_020c3b2c(q + 0x24);
        temp_r6       = data_0213fc84;
        data_0213fc84 = *(u16 *) (*(u8 **) ((u8 *) data_0213df5c + 0x47a4) + 0x24c);
        var_r7        = 0;
        do {
            if (temp_r6 & (1 << var_r7)) {
                idx  = var_r7;
                temp = *(u16 *) (*(u8 **) ((u8 *) data_0213df5c + 0x47a4) + 0x24c) & (1 << idx);
                if (temp == 0 && var_r7 != func_020c43cc(temp)) {
                    return 1;
                }
            }
            var_r7 += 1;
        } while (var_r7 < 4);
        return func_020c3b90(*(u8 **) ((u8 *) data_0213df5c + 0x47a4));
    }
    data_0213fc84 = 0;
    return 0;
}
