#include "m2c.h"

typedef struct Func020F11C8Entries {
    u16 unk_00; /* size of one entry */
    u16 unk_02;
    u8 unk_04[4]; /* the entries start here */
} Func020F11C8Entries;

typedef struct Func020F11C8Dict {
    u8 unk_00[0x6];
    u16 unk_06; /* offset of the entries, from the start of this struct */
} Func020F11C8Dict;

typedef struct Func020F11C8Obj {
    u8 unk_00[0xC];
    Func020F11C8Dict unk_0C;
} Func020F11C8Obj;

s32 func_020f11c8(void *a0, s32 a1) {
    Func020F11C8Obj *obj         = a0;
    Func020F11C8Entries *entries = (Func020F11C8Entries *) ((u8 *) &obj->unk_0C + obj->unk_0C.unk_06);

    return (s32) (entries->unk_04 + entries->unk_00 * a1);
}
