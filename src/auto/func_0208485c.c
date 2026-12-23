#include "m2c.h"

M2C_UNK func_020525f0(s32);                         /* extern */

typedef struct Func0208485CData {
    u8 unk_00[0x24];
    u8 unk_24[0x24]; /* the object func_020525f0 works on */
} Func0208485CData;

typedef struct Func0208485CSub {
    u8 unk_00[0x4];
    Func0208485CData *unk_04;
} Func0208485CSub;

typedef struct Func0208485CObj {
    u8 unk_00[0x3C];
    Func0208485CSub *unk_3C;
} Func0208485CObj;

void func_0208485c(void *arg0) {
    Func0208485CObj *obj = arg0;

    func_020525f0((s32) obj->unk_3C->unk_04->unk_24);
}
