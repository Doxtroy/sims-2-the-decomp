/* compiler: 1.2/sp2p3  */
#include "globals.h"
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
    /* 0x003B */ u8 unk_3B[0x15];
    /* 0x0050 */ s32 unk_50;
    /* 0x0054 */ u8 unk_54[0x1C];
    /* 0x0070 */ Func02083EFCEntry entries[33];
    /* 0x20EC */ u8 unk_20EC[0x44];
    /* 0x2130 */ s32 unk_2130;
    /* 0x2134 */ s32 unk_2134;
    /* 0x2138 */ s32 unk_2138;
    /* 0x213C */ u8 unk_213C[0xC];
    /* 0x2148 */ s32 unk_2148;
} Func02083EFCObj;

M2C_UNK func_02083e18(void *);                      /* extern */
M2C_UNK func_0210823c(void *, M2C_UNK *);           /* extern */

void *func_02083efc(void *arg0) {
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
    obj->unk_2130 = 0;
    obj->unk_2134 = 0;
    obj->unk_2138 = 0;
    obj->unk_2148 = 0x80000000;
    func_0210823c(obj->unk_3B, &data_02132d78);
    func_02083e18(obj);
    obj->unk_50 = 0;
    return obj;
}
