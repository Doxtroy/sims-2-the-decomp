/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Func020dc854Sub {
    u8 unk_00[0x6C];
    s32 unk_6C;
} Func020dc854Sub;

typedef struct Func020dc854Obj {
    u8 unk_000[0x14];
    s32 unk_014;
    s32 unk_018;
    u8 unk_01C[0x23C];
    s32 unk_258;
    u8 unk_25C[0xC];
    s32 unk_268;
    s32 unk_26C;
    u32 unk_270;
    u8 unk_274[0x7C];
    Func020dc854Sub *unk_2F0;
    u8 unk_2F4[0x34];
    s32 unk_328;
} Func020dc854Obj;

s32 func_020daea8();                                /* extern */
u32 func_020daf74(s32, s32, M2C_UNK);               /* extern */
s32 func_020daf90(s32, s32, s32);                   /* extern */

s32 func_020dc854(void *arg0) {
    Func020dc854Obj *obj = arg0;
    u32 temp_r1;
    u32 temp_r5;

    temp_r5 = func_020daf74(func_020daf90((obj->unk_258 - obj->unk_26C) * 0x3E8, obj->unk_018, obj->unk_014),
                            obj->unk_2F0->unk_6C, 0x10);
    temp_r1 = func_020daea8() - (obj->unk_268 + obj->unk_328);
    if ((temp_r1 >= temp_r5) && ((u32) (temp_r1 - temp_r5) > obj->unk_270)) {
        return 1;
    }
    return 0;
}
