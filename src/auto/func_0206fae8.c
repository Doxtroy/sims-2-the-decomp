/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206FAE8Vtable {
    u8 unk_00[0x18];
    void (*unk_18)(void **self);
} Func0206FAE8Vtable;

void func_0206fae8(void **arg0) {
    Func0206FAE8Vtable *vtable = *arg0;

    vtable->unk_18(arg0);
}
