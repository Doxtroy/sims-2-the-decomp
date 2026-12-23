/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv018_02149B8CObj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u16 unk_0C;
    u8 unk_0E[0x122];
    s32 unk_130;
} FuncOv018_02149B8CObj;

s32 func_ov018_02149b8c(void *arg0) {
    FuncOv018_02149B8CObj *obj = (FuncOv018_02149B8CObj *) arg0;

    if (obj->unk_130 != 0 || (obj->unk_0C == 0xB && obj->unk_0A == 0x104) || obj->unk_0C == 2) {
        return 1;
    }
    return 0;
}
