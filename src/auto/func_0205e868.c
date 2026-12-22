/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0205E868Entry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s8 unk_14;
    s8 unk_15;
    s8 unk_16;
    s8 unk_17;
    s32 unk_18;
    s16 unk_1C;
    s8 unk_1E;
    s8 unk_1F;
    s32 unk_20;
} Func0205E868Entry;

typedef struct Func0205E868Obj {
    s8 unk_00;
    u8 unk_01;
    s16 unk_02;
    s8 unk_04;
    s8 unk_05;
    u8 unk_06[2];
    Func0205E868Entry unk_08[10];
    Func0205E868Entry unk_170;
    u8 unk_194;
    s8 unk_195;
} Func0205E868Obj;

void func_0205e868(void *arg0) {
    Func0205E868Obj *obj = arg0;
    Func0205E868Entry *entry;
    u8 i;

    entry = obj->unk_08;
    do {
        entry->unk_00 = 0x80000000;
        entry->unk_18 = 0;
        entry->unk_1C = 0;
        entry->unk_1E = 1;
        entry->unk_1F = 0;
        entry->unk_20 = 0x47;
        entry->unk_04 = 0;
        entry->unk_08 = 0;
        entry->unk_0C = 0;
        entry->unk_10 = 0;
        entry->unk_15 = 0;
        entry->unk_14 = 0;
        entry->unk_16 = 0;
        entry->unk_17 = 0;
        entry++;
    } while (entry != &obj->unk_08[10]);
    obj->unk_170.unk_00 = 0x80000000;
    obj->unk_170.unk_18 = 0;
    obj->unk_170.unk_1C = 0;
    obj->unk_170.unk_1E = 1;
    obj->unk_170.unk_1F = 0;
    obj->unk_170.unk_20 = 0x47;
    obj->unk_170.unk_04 = 0;
    obj->unk_170.unk_08 = 0;
    obj->unk_170.unk_0C = 0;
    obj->unk_170.unk_10 = 0;
    obj->unk_170.unk_15 = 0;
    obj->unk_170.unk_14 = 0;
    obj->unk_170.unk_16 = 0;
    obj->unk_170.unk_17 = 0;
    obj->unk_00         = 0;
    obj->unk_05         = 1;
    obj->unk_170.unk_1E = 0;
    obj->unk_04         = 0;
    obj->unk_170.unk_1C = 0;
    obj->unk_02         = 0;
    obj->unk_170.unk_18 = 0;
    obj->unk_195        = 0;
    obj->unk_170.unk_04 = 0;
    obj->unk_170.unk_08 = 0;
    obj->unk_170.unk_0C = 0;
    obj->unk_170.unk_10 = 0;
    obj->unk_170.unk_14 = 0;
    obj->unk_170.unk_15 = 0;
    obj->unk_170.unk_16 = 0;
    obj->unk_170.unk_17 = 0;
    i                   = 0;
    do {
        obj->unk_08[i].unk_00 = 0x80000000;
        obj->unk_08[i].unk_18 = 0;
        obj->unk_08[i].unk_1C = 0;
        obj->unk_08[i].unk_1E = 0;
        obj->unk_08[i].unk_04 = 0;
        obj->unk_08[i].unk_08 = 0;
        obj->unk_08[i].unk_0C = 0;
        obj->unk_08[i].unk_10 = 0;
        obj->unk_08[i].unk_1F = 1;
        obj->unk_08[i].unk_14 = 0;
        obj->unk_08[i].unk_15 = 0;
        obj->unk_08[i].unk_16 = 0;
        obj->unk_08[i].unk_17 = 0;
        i++;
    } while (i < 10);
}
