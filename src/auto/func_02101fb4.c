/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02101FB4Entry {
    /* 0x0 */ void (*unk_00)(s32);
    /* 0x4 */ s32 unk_04;
    /* 0x8 */ struct Func02101FB4Entry *unk_08;
} Func02101FB4Entry;

void func_02101fb4(void *arg0) {
    Func02101FB4Entry *entry = arg0;

    if (entry == NULL) {
        return;
    }
    do {
        entry->unk_00(entry->unk_04);
        entry = entry->unk_08;
    } while (entry != NULL);
}
