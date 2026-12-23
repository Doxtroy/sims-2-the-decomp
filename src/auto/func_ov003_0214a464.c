/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv003_0214a464Obj {
    u8 unk_00[0x48];
    s32 unk_48[11];
    u16 unk_74;
    u16 unk_76;
} FuncOv003_0214a464Obj;

s32 func_0200fab0(s32, s32);

s32 func_ov003_0214a464(void *arg0, s32 arg1) {
    FuncOv003_0214a464Obj *obj = arg0;

    return func_0200fab0(obj->unk_48[obj->unk_76], arg1);
}
