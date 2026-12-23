#include "m2c.h"

typedef struct Func020F1264Entry {
    /* 0x0 */ u8 unk_00[0x10];
} Func020F1264Entry;

typedef struct Func020F1264Header {
    /* 0x0 */ u8 unk_00[0xA];
    /* 0xA */ u16 entriesOffset; /* bytes from the start of the header */
} Func020F1264Header;

void *func_020f1264(void *arg0, s32 arg1) {
    Func020F1264Header *header = arg0;
    Func020F1264Entry *entries = (Func020F1264Entry *) ((u8 *) header + header->entriesOffset);

    return &entries[arg1];
}
