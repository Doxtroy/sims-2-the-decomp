/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv0050214A968Vtable {
    u8 unk_00[0x24];
    void (*unk_24)(void **self, s32 arg1);
} FuncOv0050214A968Vtable;

void func_ov005_0214a968(void **arg0) {
    FuncOv0050214A968Vtable *vtable = *arg0;

    vtable->unk_24(arg0, 0);
}
