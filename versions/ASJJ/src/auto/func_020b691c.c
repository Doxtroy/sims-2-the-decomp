/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02046398(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_020b601c();                            /* extern */
M2C_UNK func_020b624c();                            /* extern */
M2C_UNK func_020b647c();                            /* extern */
M2C_UNK func_020b674c();                            /* extern */
M2C_UNK func_020bb91c(s32, M2C_UNK, s32, M2C_UNK, s32); /* extern */
extern void *data_0213df5c;
extern void *data_0213f490;
extern s32 data_0213f494;

void func_020b691c(void) {
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r2;
    s32 temp_r2_2;

    func_02046398(data_0213f494, 0, 0x1000);
    M2C_FIELD(data_0213f490, s32 *, 0x38) = (s32) M2C_FIELD(data_0213f490, s32 *, 0x34);
    temp_r1                               = M2C_FIELD(data_0213f490, s32 *, 0x34);
    switch (temp_r1) {                              /* switch 1; irregular */
        case 0:                                         /* switch 1 */
            M2C_FIELD(data_0213f490, s32 *, 0xC) = (s32) (M2C_FIELD(data_0213f490, s32 *, 0xC) - 1);
            if ((s32) M2C_FIELD(data_0213f490, s32 *, 0xC) <= 0) {
                M2C_FIELD(data_0213f490, s32 *, 0xC)  = (s32) M2C_FIELD(data_0213f490, s32 *, 0x10);
                M2C_FIELD(data_0213f490, s32 *, 0x40) = (s32) (M2C_FIELD(data_0213f490, s32 *, 0x40) + 1);
                if ((s32) M2C_FIELD(data_0213f490, s32 *, 0x40) >= 4) {
                    M2C_FIELD(data_0213f490, s32 *, 0x40) = 0;
                }
                M2C_FIELD(data_0213f490, s32 *, 0x3C) = (s32) (M2C_FIELD(data_0213f490, s32 *, 0x3C) - 1);
                if ((s32) M2C_FIELD(data_0213f490, s32 *, 0x3C) <= 0) {
                    M2C_FIELD(data_0213f490, s32 *, 0x34) = 1;
                }
            }
            func_020b624c();
            break;
        case 1:                                         /* switch 1 */
            func_020b674c();
            func_020b647c();
            break;
        case 2:                                         /* switch 1 */
            M2C_FIELD(data_0213f490, s32 *, 0xC) = (s32) (M2C_FIELD(data_0213f490, s32 *, 0xC) - 1);
            if ((s32) M2C_FIELD(data_0213f490, s32 *, 0xC) <= 0) {
                M2C_FIELD(data_0213f490, s32 *, 0xC)  = (s32) M2C_FIELD(data_0213f490, s32 *, 0x10);
                M2C_FIELD(data_0213f490, s32 *, 0x3C) = (s32) (M2C_FIELD(data_0213f490, s32 *, 0x3C) + 1);
                M2C_FIELD(data_0213f490, s32 *, 0x40) = (s32) (M2C_FIELD(data_0213f490, s32 *, 0x40) - 1);
                temp_r0                               = M2C_FIELD(data_0213f490, s32 *, 0x40);
                if ((temp_r0 >= 4) || (temp_r0 < 0)) {
                    M2C_FIELD(data_0213f490, s32 *, 0x40) = 3;
                }
                if ((s32) M2C_FIELD(data_0213f490, s32 *, 0x3C) >= 4) {
                    M2C_FIELD(data_0213f490, s32 *, 0x34) = 0;
                }
            }
            func_020b601c();
            break;
    }
    temp_r2 = M2C_FIELD(data_0213f490, s32 *, 0x34);
    if (M2C_FIELD(data_0213f490, s32 *, 0x38) != temp_r2) {
        switch (temp_r2) {                          /* switch 2; irregular */
            case 0:                                     /* switch 2 */
                M2C_FIELD(data_0213f490, s32 *, 0x3C) = 4;
                M2C_FIELD(data_0213f490, s32 *, 0x10) = 0xA;
                M2C_FIELD(data_0213f490, s32 *, 0xC)  = (s32) M2C_FIELD(data_0213f490, s32 *, 0x10);
                M2C_FIELD(data_0213f490, s32 *, 0x40) = 0;
                break;
            case 1:                                     /* switch 2 */
                M2C_FIELD(data_0213f490, s32 *, 8)    = 0x10;
                M2C_FIELD(data_0213f490, s32 *, 0x14) = 0;
                M2C_FIELD(data_0213f490, s32 *, 0x10) = 5;
                M2C_FIELD(data_0213f490, s32 *, 0xC)  = (s32) M2C_FIELD(data_0213f490, s32 *, 0x10);
                M2C_FIELD(data_0213f490, s32 *, 0x18) = 1;
                M2C_FIELD(data_0213f490, s32 *, 0x20) = 0;
                M2C_FIELD(data_0213f490, s32 *, 0x44) = 0xA;
                break;
            case 2:                                     /* switch 2 */
                M2C_FIELD(data_0213f490, s32 *, 0x3C) = 0;
                M2C_FIELD(data_0213f490, s32 *, 0x10) = 2;
                M2C_FIELD(data_0213f490, s32 *, 0xC)  = (s32) M2C_FIELD(data_0213f490, s32 *, 0x10);
                break;
        }
    }
    if (M2C_FIELD(data_0213f490, u8 *, 0x48) == 0) {
        s32 *p    = (s32 *) ((u8 *) data_0213df5c + 0x4698);
        temp_r2_2 = M2C_FIELD(data_0213f490, s32 *, 0x1C);
        if (temp_r2_2 >= *p) {
            *p = temp_r2_2;
        }
    }
    func_020bb91c(M2C_FIELD(data_0213f490, s32 *, 0) + 0x1A4, 1, data_0213f494, 0x1000, 0);
}
