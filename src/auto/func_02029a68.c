/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02029A68Src {
    u8 unk_00[0x10];
    u8 unk_10;
} Func02029A68Src;

typedef struct Func02029A68Obj {
    u8 unk_00[0x18];
    Func02029A68Src unk_18;
} Func02029A68Obj;

void func_02018aa8(M2C_UNK, M2C_UNK);

void func_02029a68(s32 arg0, s32 arg1) {
    Func02029A68Obj *obj = (Func02029A68Obj *) arg0;
    Func02029A68Src *src = (Func02029A68Src *) arg1;

    func_02018aa8((s32) &obj->unk_18, (s32) src);
    obj->unk_18.unk_10 = src->unk_10;
}
