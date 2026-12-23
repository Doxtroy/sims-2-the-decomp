/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020187BCObj Func020187BCObj;

typedef struct Func020187BCVtable {
    u8 unk_00[0x10];
    s32 (*unk_10)(Func020187BCObj *);
} Func020187BCVtable;

struct Func020187BCObj {
    Func020187BCVtable *vtable;
};

Func020187BCObj *func_01ffae94();                   /* extern */

s32 func_020187bc(void) {
    s32 result;
    Func020187BCObj *obj;

    result = 0;
    obj    = func_01ffae94();
    if (obj != NULL) {
        result = obj->vtable->unk_10(obj);
    }
    return result;
}
