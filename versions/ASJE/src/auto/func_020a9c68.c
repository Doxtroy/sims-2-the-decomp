/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a;
    u16 b;
} U16Pair;

s32 func_0204f688(s32, U16Pair, void *, s32, u32 *);
void func_020a96c0(s16 *, u8 *);
extern u8 data_02125510;
extern s32 data_0213d81c;

void func_020a9c68(u8 *arg0) {
    u32 sp4;
    s16 sp8[32];
    // DECL-BEGIN
    u16 temp_r2_b;
    u8 temp_r2_3;
    u32 var_lr;
    s32 var_r2;
    u8 temp_r1_3;
    s32 var_r3;
    u8 *temp_r2_2;
    u8 temp_r1_2;
    u32 temp_ip;
    u8 *var_r5;
    u16 temp_r3_2;
    s32 var_r4;
    // DECL-END

    if (func_0204f688(data_0213d81c, *(U16Pair *) (arg0 + 0x8CC), &data_02125510, 0x27,
                      (var_r4 = 0, var_r5 = (u8 *) sp8, &sp4)) == 0) {
        sp4 = 0x27;
    }
    temp_r3_2 = *(u16 *) (arg0 + 0x8C8);
    if (((temp_r3_2 & 0x440) && ((s8) arg0[0x8E6] != 1)) ||
        (((temp_r2_b = *(u16 *) (arg0 + 0x8CA)) & 0x440) && ((s8) arg0[0x8E6] == 1))) {
        var_r5[0] = 2;
        var_r5[1] = 0;
        var_r5 += 2;
        var_r4 += 1;
    } else if (((temp_r3_2 & 0x82) && ((s8) arg0[0x8E6] != -1)) || ((temp_r2_b & 0x82) && ((s8) arg0[0x8E6] == -1))) {
        var_r5[0] = 3;
        var_r5[1] = 0;
        var_r5 += 2;
        var_r4 += 1;
    }
    if (*(u16 *) (arg0 + 0x8C8) & 0x810) {
        var_r5[0] = 9;
        var_r5[1] = 0;
        var_r5 += 2;
        var_r4 += 1;
    } else if ((*(u16 *) (arg0 + 0x8CA) & 0x810) && !(*(u16 *) (arg0 + 0x8C4) & 0x810)) {
        var_r5[0] = 9;
        var_r3    = 0;
        var_r5[1] = 0;
        var_r5 += 2;
        var_r4 += 1;
        do {
            temp_r2_2 = arg0 + var_r3;
            temp_r1_3 = temp_r2_2[0x8E3];
            var_r3 += 1;
            if (temp_r1_3 == 0xD) {
                temp_r2_2[0xA60] = 0xD;
            }
        } while (var_r3 < 3);
    }
    temp_r2_3 = arg0[0x8D0];
    if ((temp_r2_3 & 2) && (sp4 >= 0x1A) && (sp4 <= 0x27) && (sp4 != arg0[0xA56])) {
        var_r5[0] = 1;
        var_r5[1] = (u8) (sp4 - 0x1A);
        var_r2    = arg0[0x8E8];
        if (arg0[0x8E9] != 0) {
            var_r2 += 1;
            if ((s32) var_r2 >= 3) {
                var_r2 = 0;
            }
        }
        temp_r1_2 = var_r5[1];
        var_r5 += 2;
        (arg0 + var_r2)[0xA60] = temp_r1_2;
        var_r4 += 1;
    } else if ((temp_r2_3 & 4) && ((arg0 + arg0[0x8E8])[0x8E3] != 0xD)) {
        var_r5[0] = 1;
        var_r5[1] = 0xD;
        var_r5 += 2;
        var_r4 += 1;
        if (arg0[0x8E9] == 0) {
            (arg0 + arg0[0x8E8])[0xA60] = 0xD;
        }
    }
    var_r5[0] = 0xA;
    var_r5[1] = 0;
    func_020a96c0(sp8, arg0 + 0x8E0);
    if (arg0[0xA55] != 2) {
        return;
    }
    temp_ip = var_r4 + 1;
    var_lr  = 0;
    if (temp_ip != 0) {
        do {
            var_r5 = *(u8 **) (arg0 + 0x958);
            *(u8 **) (arg0 + 0x958) += 2;
            var_r5[0] = ((u8 *) sp8)[var_lr * 2];
            var_r5[1] = ((u8 *) sp8)[var_lr * 2 + 1];
            var_lr += 1;
        } while (var_lr < temp_ip);
    }
    var_r3                  = 0;
    *(u16 *) (arg0 + 0xA4E) = (u16) (*(u16 *) (arg0 + 0xA4E) + (var_r4 + 1));
    do {
        (*(u8 **) (arg0 + 0x958))[var_r3 * 2] = 0xA;
        var_r3 += 1;
    } while (var_r3 < 8);
}
