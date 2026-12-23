/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020460D4Obj Func020460D4Obj;

typedef struct Func020460D4Vtable {
    u8 unk_00[0x44];
    void (*unk_44)(Func020460D4Obj *, M2C_UNK, s32, M2C_UNK);
} Func020460D4Vtable;

struct Func020460D4Obj {
    Func020460D4Vtable *vtable;
    u8 unk_04[0x4];
    s32 unk_08;
};

void func_020460d4(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Func020460D4Obj *obj = arg0;

    obj->vtable->unk_44(obj, arg1, obj->unk_08, arg2);
}
