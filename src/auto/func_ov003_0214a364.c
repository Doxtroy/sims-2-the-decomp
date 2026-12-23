/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv0030214A364Obj {
    u8 unk_00[0x48];
    s32 unk_48[11];
    u16 unk_74;
    u16 unk_76;
} FuncOv0030214A364Obj;

s32 func_0200e168(s32);
void func_0200fae4(s32, s32, s32);

void func_ov003_0214a364(void *arg0, s32 arg1) {
    FuncOv0030214A364Obj *obj = arg0;
    s32 t;
    u32 idx;
    t    = func_0200e168(2);
    idx  = obj->unk_76;
    arg1 = arg1 + t;
    func_0200fae4(obj->unk_48[idx], 2, (u8) arg1);
}
