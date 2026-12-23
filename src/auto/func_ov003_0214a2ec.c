/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv0030214A2ECObj {
    u8 unk_00[0x48];
    s32 unk_48[11];
    u16 unk_74;
    u16 unk_76;
} FuncOv0030214A2ECObj;

s32 func_0200e168(s32);
void func_0200fae4(s32, s32, s32);

void func_ov003_0214a2ec(void *arg0, s32 arg1) {
    FuncOv0030214A2ECObj *obj = arg0;
    s32 t;
    u32 idx;
    t    = func_0200e168(1);
    idx  = obj->unk_76;
    arg1 = arg1 + t;
    func_0200fae4(obj->unk_48[idx], 1, (u8) arg1);
}
