/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func01FFDA98Info {
    u8 unk_00[0x18];
    s32 unk_18;
    s32 (*unk_1C)(s32 *, s32, u8);
    u8 unk_20[0x2C];
    u32 unk_4C[8];
} Func01FFDA98Info;

typedef struct Func01FFDA98Obj {
    u8 *unk_00;
    Func01FFDA98Info *unk_04;
    s32 unk_08;
    u8 unk_0C[0x8];
    void (*unk_14)(struct Func01FFDA98Obj *);
    u8 unk_18[0x76];
    u8 unk_8E;
    u8 unk_8F[0x1D];
    u8 unk_AC;
    u8 unk_AD[0xB];
    s32 *unk_B8;
    u8 unk_BC[0xC8];
    s32 unk_184;
} Func01FFDA98Obj;

void func_01ffda98(void *arg0) {
    Func01FFDA98Obj *obj = arg0;
    s32 temp_r1;
    s32 var_r0;
    s32 var_r0_2;
    u8 temp_r4;
    u8 var_r5;
    Func01FFDA98Info *temp_ip;

    if (!(obj->unk_08 & 0x200)) {
        obj->unk_AC = obj->unk_00[1];
        temp_r4     = obj->unk_AC;
        obj->unk_08 = obj->unk_08 | 4;
        obj->unk_B8 = &obj->unk_184;
        if (obj->unk_14 != NULL) {
            var_r5 = obj->unk_8E;
        } else {
            var_r5 = 0;
        }
        if (var_r5 == 1) {
            obj->unk_08 = obj->unk_08 & ~0x40;
            obj->unk_14(obj);
            if (obj->unk_14 != NULL) {
                var_r5 = obj->unk_8E;
            } else {
                var_r5 = 0;
            }
            var_r0 = obj->unk_08 & 0x40;
        } else {
            var_r0 = 0;
        }
        if ((var_r0 == 0) && ((temp_ip = obj->unk_04, temp_r1 = temp_ip->unk_18, (temp_r1 == 0)) ||
                              !((1 << (temp_r4 & 0x1F)) & temp_ip->unk_4C[(u32) temp_r4 >> 5]) ||
                              (temp_ip->unk_1C(obj->unk_B8, temp_r1, temp_r4) == 0))) {
            *obj->unk_B8 = obj->unk_00[2] & 1;
        }
        if (var_r5 == 2) {
            obj->unk_08 = obj->unk_08 & ~0x40;
            obj->unk_14(obj);
            if (obj->unk_14 != NULL) {
                var_r5 = obj->unk_8E;
            } else {
                var_r5 = 0;
            }
            var_r0_2 = obj->unk_08 & 0x40;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 0) {
            if (*obj->unk_B8 != 0) {
                obj->unk_08 = obj->unk_08 | 1;
            } else {
                obj->unk_08 = obj->unk_08 & ~1;
            }
        }
        if (var_r5 == 3) {
            obj->unk_08 = obj->unk_08 & ~0x40;
            obj->unk_14(obj);
        }
    }
    obj->unk_00 = obj->unk_00 + 3;
}
