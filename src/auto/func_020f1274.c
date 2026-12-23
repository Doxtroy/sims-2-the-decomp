#include "m2c.h"

typedef struct Func020F1274Entry {
    /* 0x0 */ u8 unk_00[0x10];
} Func020F1274Entry;

typedef struct Func020F1274Header {
    /* 0x0 */ u8 unk_00[8];
    /* 0x8 */ u16 entriesOffset; /* bytes from the start of the header */
} Func020F1274Header;

void *func_020f1274(void *arg0, s32 arg1) {
    Func020F1274Header *header = arg0;
    Func020F1274Entry *entries = (Func020F1274Entry *) ((u8 *) header + header->entriesOffset);

    return &entries[arg1];
}
