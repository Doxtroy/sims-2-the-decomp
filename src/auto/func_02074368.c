/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02074368Entry {
    u8 unk_0;
    u8 unk_1;
} Func02074368Entry;

typedef struct Func02074368Obj {
    Func02074368Entry unk_00[0x1E];
} Func02074368Obj;

u16 func_02074368(s32 arg0) {
    Func02074368Obj *obj = (Func02074368Obj *) arg0;
    u16 count;
    u8 i;

    count = 0;
    i     = 0;
    do {
        if (obj->unk_00[i].unk_1 != 0) {
            count += 1;
        }
        i += 1;
    } while ((u32) i < 0x1EU);
    return count;
}
