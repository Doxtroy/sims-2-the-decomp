/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func020ecb6cNd {
    s32 w0;
    u32 size;
    s32 w8;
    struct Func020ecb6cNd *next;
} Func020ecb6cNd;

typedef struct Func020ecb6cHeap {
    Func020ecb6cNd *head;
    u8 unk_04[0xE];
    u16 f;
} Func020ecb6cHeap;

typedef struct Func020ecb6cObj {
    u8 unk_00[0x24];
    Func020ecb6cHeap h;
} Func020ecb6cObj;

s32 func_020ecc34(Func020ecb6cHeap *, Func020ecb6cNd *, u32, u32, s32);

s32 func_020ecb6c(Func020ecb6cObj *p, u32 a, s32 align) {
    Func020ecb6cHeap *h = &p->h;
    Func020ecb6cNd *n;
    Func020ecb6cNd *found;
    u32 best;
    u32 bestpos;
    s32 nofirst;
    u32 sz;
    u32 pos;
    u8 *data;

    nofirst = (u16) (h->f & 1) == 0;
    found   = 0;
    bestpos = 0;
    best    = -1;
    n       = h->head;
    if (n != 0) {
        do {
            data = (u8 *) n + 0x10;
            pos  = ~(align - 1) & ((align - 1) + (u32) data);
            sz   = n->size;
            if (sz >= a + (pos - (u32) data) && best > sz) {
                found   = n;
                best    = sz;
                bestpos = pos;
                if (nofirst != 0 || sz == a) {
                    break;
                }
            }
            n = n->next;
        } while (n != 0);
    }
    if (found == 0) {
        return 0;
    }
    return func_020ecc34(h, found, bestpos, a, 0);
}
