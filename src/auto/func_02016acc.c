/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02016accSub {
    u8 unk_00[0x2];
    u16 unk_02;
} Func02016accSub;

typedef struct Func02016accInfo {
    u8 unk_00[0x6];
    u16 unk_06;
} Func02016accInfo;

typedef struct Func02016accTimer {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} Func02016accTimer;

typedef struct Func02016accObj {
    u8 unk_00[0x4];
    s32 unk_04;
    u8 unk_08[0x10];
    Func02016accTimer unk_18;
    u8 unk_1C[0x4];
    Func02016accSub *unk_20;
    u16 unk_24;
    u8 unk_26[0x2];
    s32 unk_28;
} Func02016accObj;

M2C_UNK func_0201691c(void *);                            /* extern */
Func02016accInfo *func_0204456c(u16);                     /* extern */

void *func_02016acc(void *arg0) {
    Func02016accObj *o = arg0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    u16 temp_r2;
    u8 temp_r1;
    Func02016accInfo *temp_r0_5;
    Func02016accTimer *temp_r0_6;
    Func02016accTimer *temp_r0_7;

    if (!(o->unk_04 & 0x10)) {
        return arg0;
    }
    temp_r1 = o->unk_18.unk_00;
    if (temp_r1 == 0) {
        return arg0;
    }
    o->unk_18.unk_00 = (u8) (temp_r1 - 1);
    if (o->unk_18.unk_00 != 0) {
        return arg0;
    }
    if (o->unk_24 == 0xFFFF) {
        o->unk_18.unk_03 = (u8) (o->unk_18.unk_03 + 1);
        temp_r0_5        = func_0204456c(o->unk_20->unk_02);
        if ((s32) o->unk_18.unk_03 >= (s32) temp_r0_5->unk_06) {
            o->unk_18.unk_03 = 0U;
            o->unk_04        = (s32) (o->unk_04 | 0x400000);
        }
        temp_r2 = temp_r0_5->unk_06;
        if (((temp_r2 - 1) == o->unk_18.unk_03) || (temp_r2 == 1)) {
            o->unk_04 = (s32) (o->unk_04 | 0x400000);
        }
        o->unk_18.unk_00 = (u8) o->unk_18.unk_01;
        temp_r0_6        = &o->unk_18;
        if (temp_r0_6->unk_02 == temp_r0_6->unk_03) {
            temp_r0_4 = o->unk_04 & 0x80;
            if (temp_r0_4 == 0) {
                return (void *) temp_r0_4;
            }
        }
        temp_r0_3 = o->unk_04 | 0x80;
        o->unk_04 = temp_r0_3;
        return (void *) temp_r0_3;
    }
    if (o->unk_04 & 0x400000) {
        return arg0;
    }
    o->unk_28 = (s32) (o->unk_28 + 1);
    func_0201691c(arg0);
    temp_r0_7 = &o->unk_18;
    if (temp_r0_7->unk_02 == temp_r0_7->unk_03) {
        temp_r0_2 = o->unk_04 & 0x80;
        if (temp_r0_2 == 0) {
            return (void *) temp_r0_2;
        }
    }
    temp_r0   = o->unk_04 | 0x80;
    o->unk_04 = temp_r0;
    return (void *) temp_r0;
}
