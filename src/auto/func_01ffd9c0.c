/* compiler: 1.2/sp2p3  */
#include "m2c.h"

void func_020f09a0(u32, const u32 *, u32);

typedef struct Func01ffd9c0Obj {
    u8 *unk_00;
    u8 unk_04[4];
    s32 unk_08;
    u8 unk_0C[0xC];
    void (*unk_18)(struct Func01ffd9c0Obj *);
    u8 unk_1C[0x73];
    u8 unk_8F;
} Func01ffd9c0Obj;

void func_01ffd9c0(void *arg0) {
    Func01ffd9c0Obj *obj = arg0;
    u32 sp0;
    s32 flags;
    s32 var_r0;
    u8 var_r4;

    flags = obj->unk_08;
    if (!(flags & 0x200) && (flags & 1)) {
        if (obj->unk_18 != NULL) {
            var_r4 = obj->unk_8F;
        } else {
            var_r4 = 0;
        }
        if (var_r4 == 1) {
            obj->unk_08 &= ~0x40;
            obj->unk_18(obj);
            if (obj->unk_18 != NULL) {
                var_r4 = obj->unk_8F;
            } else {
                var_r4 = 0;
            }
            var_r0 = obj->unk_08 & 0x40;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            sp0 = obj->unk_00[1];
            if (!(obj->unk_08 & 0x100)) {
                func_020f09a0(0x14, &sp0, 1);
            }
        }
        if (var_r4 == 3) {
            obj->unk_08 &= ~0x40;
            obj->unk_18(obj);
        }
    }
    obj->unk_00 += 2;
}
