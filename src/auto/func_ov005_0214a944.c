/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv0050214A944Vtable {
    u8 unk_00[0x24];
    void (*unk_24)(void **self, s32 arg1);
} FuncOv0050214A944Vtable;

void func_ov005_0214a944(void **arg0) {
    FuncOv0050214A944Vtable *vtable = *arg0;

    vtable->unk_24(arg0, 1);
}
