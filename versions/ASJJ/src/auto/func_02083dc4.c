/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02083EFCItem {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Func02083EFCItem; /* size 0x10 */

typedef struct Func02083EFCEntry {
    /* 0x00 */ Func02083EFCItem items[15];
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ s32 unk_F4;
    /* 0xF8 */ s8 unk_F8;
    /* 0xF9 */ u8 unk_F9[3];
} Func02083EFCEntry; /* size 0xFC */

typedef struct Func02083EFCObj {
    /* 0x0000 */ u8 unk_00[8];
    /* 0x0008 */ s32 unk_08;
    /* 0x000C */ u8 unk_0C[0x18];
    /* 0x0024 */ s32 unk_24;
    /* 0x0028 */ s32 unk_28;
    /* 0x002C */ s32 unk_2C;
    /* 0x0030 */ s32 unk_30;
    /* 0x0034 */ s32 unk_34;
    /* 0x0038 */ u8 unk_38[3];
    /* 0x003B */ s8 unk_3B[0x1D];
    /* 0x0058 */ s32 unk_58;
    /* 0x005C */ u8 unk_5C[0x1C];
    /* 0x0078 */ Func02083EFCEntry entries[33];
    /* 0x20F4 */ u8 unk_20F4[0x44];
    /* 0x2138 */ s32 unk_2138;
    /* 0x213C */ s32 unk_213C;
    /* 0x2140 */ s32 unk_2140;
    /* 0x2144 */ u8 unk_2144[0xC];
    /* 0x2150 */ s32 unk_2150;
} Func02083EFCObj;

M2C_UNK func_02083ce0(void *);                      /* extern */

void *func_02083dc4(void *arg0) {
    Func02083EFCObj *obj = arg0;
    Func02083EFCEntry *entry;
    Func02083EFCItem *item;

    obj->unk_08 = 0;
    obj->unk_24 = 0x80000000;
    obj->unk_28 = 0x80000000;
    obj->unk_2C = 0;
    obj->unk_30 = 0;
    obj->unk_34 = 0;
    entry       = obj->entries;
    do {
        item = entry->items;
        do {
            item->unk_00 = 0;
            item->unk_04 = 0;
            item->unk_08 = 0;
            item++;
        } while (item != &entry->items[15]);
        entry->unk_F4 = 0x80000000;
        entry->unk_F8 = 0;
        entry++;
    } while (entry != &obj->entries[33]);
    obj->unk_2138  = 0;
    obj->unk_213C  = 0;
    obj->unk_2140  = 0;
    obj->unk_2150  = 0x80000000;
    obj->unk_3B[0] = -0x10;  // default name: two characters of two bytes (F0 8F, F0 B6)
    obj->unk_3B[1] = -0x71;
    obj->unk_3B[2] = -0x10;
    obj->unk_3B[3] = -0x4A;
    obj->unk_3B[4] = 0;
    func_02083ce0(obj);
    obj->unk_58 = 0;
    return obj;
}
