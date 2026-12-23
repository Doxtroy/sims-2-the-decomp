#include "m2c.h"

M2C_UNK func_02052800(s32);                         /* extern */

typedef struct Func02084874Data {
    u8 unk_00[0x24];
    u8 unk_24[0x24]; /* the object func_02052800 works on */
} Func02084874Data;

typedef struct Func02084874Sub {
    u8 unk_00[0x4];
    Func02084874Data *unk_04;
} Func02084874Sub;

typedef struct Func02084874Obj {
    u8 unk_00[0x3C];
    Func02084874Sub *unk_3C;
} Func02084874Obj;

void func_02084874(void *arg0) {
    Func02084874Obj *obj = arg0;

    func_02052800((s32) obj->unk_3C->unk_04->unk_24);
}
