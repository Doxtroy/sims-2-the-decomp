/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213daec;
extern u8 data_0213dae8;
extern u16 data_0211e308[];
M2C_UNK func_0204450c(u16);
M2C_UNK func_020445ec(u16);
M2C_UNK func_020451a8();
M2C_UNK func_020fbadc(u8 *);

/* Picks the language of the texts: the Japanese game only has number 0. */
void func_020524e8(void) {
    u8 sp0[0x50];
    s32 var_r4;
    data_0213daec = 1;
    func_020fbadc(sp0);
    var_r4 = sp0[0];
    if (var_r4 != 0) {
        var_r4 = 0;
    }
    if (var_r4 >= 1) {
        var_r4 = 0;
    }
    if ((data_0213daec != var_r4) && (data_0213daec != 1)) {
        func_0204450c(data_0211e308[data_0213daec]);
    }
    func_020445ec(data_0211e308[var_r4]);
    func_020451a8();
    data_0213daec = var_r4;
    data_0213dae8 = 0x2C;
}
