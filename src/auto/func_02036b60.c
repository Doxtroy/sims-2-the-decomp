/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02036b60Src {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02036b60Src;

typedef struct Func02036b60Obj {
    u8 unk_00[0x18];
    Func02036b60Src unk_18;
} Func02036b60Obj;

void func_02018aa8(void *, void *);

void func_02036b60(s32 arg0, s32 arg1) {
    Func02036b60Obj *obj = (Func02036b60Obj *) arg0;
    Func02036b60Src *src = (Func02036b60Src *) arg1;

    func_02018aa8(&obj->unk_18, src);
    obj->unk_18.unk_10 = src->unk_10;
}
