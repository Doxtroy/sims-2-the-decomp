/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02091060Obj {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[1]; /* indexed by arg1, real length unknown */
} Func02091060Obj;

void func_0208b148(M2C_UNK, M2C_UNK);
void func_0208b4fc(M2C_UNK, M2C_UNK);

void func_02091060(s32 arg0, s32 arg1) {
    Func02091060Obj *obj = (Func02091060Obj *) arg0;

    if (obj->unk_10[arg1] == 0xD) {
        func_0208b148(arg0, arg1);
        return;
    }
    func_0208b4fc(arg0, arg1);
}
