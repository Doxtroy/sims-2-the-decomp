/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func01ffb068Entry {
    /* 0x0 */ u16 unk_00[2];
    /* 0x4 */ u16 unk_04;
} Func01ffb068Entry; /* size 0x6 */

typedef struct Func01ffb068Obj {
    /* 0x0 */ u8 unk_00[4];
    /* 0x4 */ Func01ffb068Entry *unk_04;
    /* 0x8 */ s8 unk_08;
    /* 0x9 */ u8 unk_09[3];
    /* 0xC */ u16 unk_0C;
} Func01ffb068Obj;

static inline s8 Func01ffb068HasEntry(Func01ffb068Obj *obj) {
    s32 i;
    u16 count = obj->unk_0C;

    for (i = 0; i < count; i++) {
        if (obj->unk_04[i].unk_04 != 0xFFFF) {
            return 1;
        }
    }
    return 0;
}

void func_01ffb068(void *arg0, void *arg1, u16 arg2) {
    Func01ffb068Obj *obj = arg0;

    obj->unk_0C = arg2;
    if (arg2 == 0) {
        return;
    }
    obj->unk_04 = arg1;
    obj->unk_08 = Func01ffb068HasEntry(obj);
}
