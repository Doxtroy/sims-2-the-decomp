/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020f28b8Data {
    u8 unk_00[0x4];
    u16 unk_04;
} Func020f28b8Data;

typedef struct Func020f28b8Arg {
    s32 unk_00;
    u8 unk_04[0x4];
    Func020f28b8Data *unk_08;
} Func020f28b8Arg;

M2C_UNK func_020f22a0(void *, M2C_UNK, s32, M2C_UNK); /* extern */

void func_020f28b8(M2C_UNK arg0, void *arg1, M2C_UNK arg2) {
    Func020f28b8Arg *a = arg1;
    s32 temp_r1;
    s32 var_ip;
    Func020f28b8Data *temp_r0;

    temp_r0 = a->unk_08;
    var_ip  = a->unk_00;
    temp_r1 = temp_r0->unk_04 << 0xC;
    if (var_ip >= temp_r1) {
        var_ip = temp_r1 - 1;
    } else if (var_ip < 0) {
        var_ip = 0;
    }
    func_020f22a0(temp_r0, arg2, var_ip, arg0);
}
