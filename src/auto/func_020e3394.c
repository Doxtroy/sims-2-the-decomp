/* compiler: 1.2/sp3 -nointerworking */
#include "m2c.h"

typedef struct BitStream {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStream;

typedef struct PermDec {
    u8 pad0[0x10];
    u8 perm[16];
    u32 size;
    u32 base;
} PermDec;

void lbl_020e33ac(BitStream *bs, u32 *base, u32 *size, u8 *perm);

void func_020e3394(PermDec *d, BitStream *bs) {
    lbl_020e33ac(bs, &d->base, &d->size, d->perm);
}
