#include "engine.h"
#include "m2c.h"

typedef struct Func0201CCE8Owner {
    u8 unk_00[0xE0];
    s32 unk_E0;
} Func0201CCE8Owner;

typedef struct Func0201CCE8Obj {
    u8 unk_00[0x38];
    Func0201CCE8Owner *unk_38;
} Func0201CCE8Obj;

void func_01ffac40(void *, void *);

void func_0201cce8(s32 arg0) {
    Func0201CCE8Obj *obj = (Func0201CCE8Obj *) arg0;

    func_01ffac40(&obj->unk_38->unk_E0, obj);
}
