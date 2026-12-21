#include "m2c.h"

typedef struct Func020f0e9cHeader {
    u32 signature;
    u16 byteOrder;
    u16 version;
    u32 fileSize;
    u16 headerSize;
    u16 dataBlocks;
} Func020f0e9cHeader;

typedef struct Func020f0e9cBlocks {
    s32 offset[2];
} Func020f0e9cBlocks;

void *func_020f0e9c(void *arg0) {
    Func020f0e9cHeader *hdr = arg0;
    Func020f0e9cBlocks *blk;

    blk = (Func020f0e9cBlocks *) ((u8 *) hdr + hdr->headerSize);
    if (hdr->dataBlocks == 1) {
        if (hdr->signature == 0x30585442) {
            return (u8 *) hdr + blk->offset[0];
        }
        return NULL;
    }
    return (u8 *) hdr + blk->offset[1];
}
