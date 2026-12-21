/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0201180cObj {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u8 unk_08[2];
    /* 0x00A */ s16 unk_0A;
    /* 0x00C */ s16 unk_0C;
    /* 0x00E */ u8 unk_0E[0x13E];
    /* 0x14C */ u8 unk_14C[4];
} Func0201180cObj;

typedef struct Func0201180cMsg {
    /* 0x0 */ u16 *unk_00;
    /* 0x4 */ u16 unk_04;
    /* 0x6 */ u16 unk_06;
} Func0201180cMsg;

M2C_UNK func_02014e5c(void *, u16 *, u16);          /* extern */
M2C_UNK func_020b9a24(void *, u16, u16 *, u16);     /* extern */

void func_0201180c(void *arg0, s16 arg1, s16 arg2, void *arg3) {
    Func0201180cObj *obj = arg0;
    Func0201180cMsg *msg = arg3;
    u16 *data;

    obj->unk_0C = arg1;
    obj->unk_0A = arg2;
    data        = msg->unk_00;
    if (*data == 0x135) {
        func_020b9a24(obj->unk_14C, msg->unk_04, NULL, 0U);
    } else {
        func_020b9a24(obj->unk_14C, msg->unk_04, data, msg->unk_06);
    }
    func_02014e5c(obj, msg->unk_00, msg->unk_06);
    if (arg1 == 3) {
        obj->unk_04 &= ~4;
    }
}
