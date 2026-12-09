/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0200ABD8Obj {
    u8 unk_000[0x214];
    u8 unk_214[4];
    u16 unk_218;
} Func0200ABD8Obj;

M2C_UNK func_02011734();
M2C_UNK func_020884cc(void *, void *);

void func_0200abd8(Func0200ABD8Obj *arg0) {
    func_02011734();
    if (((u32) (arg0->unk_218 << 0x1F) >> 0x1F) != 1) {
        return;
    }
    func_020884cc(arg0->unk_214, arg0);
}
