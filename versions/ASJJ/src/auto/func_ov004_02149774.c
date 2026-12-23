/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213df5c;
extern u8 data_ov004_0214a22c[];
extern u8 data_ov004_0214a234[];

void func_0203ce08(s32);
void func_02051b54(s32, s32, s32);
u8 *func_020524a8(s32);
s32 func_0205134c(s32, s32, s32, u8 *, s32);
void *func_020733e0(u8 *);
void func_02050984(void *, s32);
s32 func_0207354c(u8 *, s32);
s32 func_020646f8(u8 *, s32);
s32 func_02077ec0(u8 *, s32);

void func_ov004_02149774(u8 *arg0, s32 *arg1) {
    u8 i;
    s32 st;
    u8 id;
    u8 *name;

    func_0203ce08(1);
    func_02051b54(3, 0, 0);
    if (arg0[0x26] == 0) {
        name  = func_020524a8(arg0[0x25] + 0x143);
        *arg1 = func_0205134c(*arg1, 0x80, 8, name, 1);
    } else {
        name  = func_020524a8(0xA11);
        *arg1 = func_0205134c(*arg1, 8, 8, name, 0);
        name  = func_020524a8(0x7E0);
        *arg1 = func_0205134c(*arg1, 0xAA, 8, name, 0);
        func_02051b54(3, 0, -1);
        func_02050984(func_020733e0(data_0213df5c + 0x4200), 0);
        name  = func_020524a8(0x95C);
        *arg1 = func_0205134c(*arg1, 0xEA, 0x16, name, 1);
        func_02051b54(3, 0, 0);
    }
    i = 0;
    do {
        st = 3;
        if (func_0207354c(data_0213df5c + 0x4200, id = data_ov004_0214a22c[i]) != 0) {
            if (id != 0x14 || func_020646f8(data_0213df5c, 0x15) != 0) {
                if (arg0[0x26] == 0) {
                    if (func_02077ec0(data_0213df5c + 0x21E4, id) != 0) {
                        st = 0;
                    } else {
                        st = 3;
                    }
                } else if (func_02077ec0(data_0213df5c + 0x21E4, id) != 0) {
                    st = 0;
                } else if (func_0207354c(data_0213df5c + 0x4200, id) != 0) {
                    st = 3;
                }
            }
        }
        func_02051b54(3, st, 0);
        name  = func_020524a8(id + 0x43);
        *arg1 = func_0205134c(*arg1, 0x2D, data_ov004_0214a234[i] + 8, name, 0);
        i++;
    } while (i < 5);
    arg0[0x24] = 0;
}
