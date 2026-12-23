/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02049488Obj {
    u16 unk_00;
    u16 unk_02; /* bits 9-13 hold the value returned here */
} Func02049488Obj;

u16 func_02049488(void *arg0) {
    Func02049488Obj *obj = arg0;

    return (u16) (((s32) obj->unk_02 >> 9) & 0x1F);
}
