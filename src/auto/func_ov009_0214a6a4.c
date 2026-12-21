/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv009_0214a6a4Sub {
    u8 unk_00[0x3C];
    u8 unk_3C[0x60];
    s32 unk_9C;
    u8 unk_A0[0x30];
    s32 unk_D0;
} FuncOv009_0214a6a4Sub;

typedef struct FuncOv009_0214a6a4Obj {
    u8 unk_00[0x90];
    FuncOv009_0214a6a4Sub *unk_90;
} FuncOv009_0214a6a4Obj;

void func_020d59bc(s32);
void func_ov009_0214b494(void *, s32);

void func_ov009_0214a6a4(void *arg0) {
    FuncOv009_0214a6a4Obj *obj = arg0;
    FuncOv009_0214a6a4Sub *p;
    s32 v;

    p = obj->unk_90;
    if (p->unk_9C == 3) {
        v = 4;
    } else {
        v = 2;
    }
    p->unk_9C = v;
    if (p->unk_9C == 2) {
        if (p->unk_D0 == 0) {
            p->unk_9C = 0;
        }
    }
    func_ov009_0214b494(p->unk_3C, p->unk_9C);
    func_020d59bc(0x26F);
}
