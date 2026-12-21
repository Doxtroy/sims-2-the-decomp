/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func02018a60Obj {
    M2C_UNK *unk_00;
    u8 unk_04[0x44];
    s32 unk_48;
    s32 unk_4C;
} Func02018a60Obj;

M2C_UNK **func_020461c4(M2C_UNK **);
void func_02018bd8(s32 *);
void func_02018af0(s32 *, s32);

void *func_02018a60(void *arg0) {
    Func02018a60Obj *obj = (Func02018a60Obj *) arg0;

    func_020461c4((M2C_UNK **) obj);
    obj->unk_00 = &data_02130118;
    func_02018bd8(&obj->unk_48);
    obj->unk_4C = 0;
    func_02018af0(&obj->unk_48, (s32) obj);
    return obj;
}
