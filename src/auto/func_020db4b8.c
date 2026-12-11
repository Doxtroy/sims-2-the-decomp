/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Func020db4b8Obj Func020db4b8Obj;
struct Func020db4b8Obj {
    u8 unk_00[0xAC];
    void (*unk_AC)(Func020db4b8Obj *);
};

void func_020db4b8(Func020db4b8Obj *arg0) {
    arg0->unk_AC(arg0);
}
