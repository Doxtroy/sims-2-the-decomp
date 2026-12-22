/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStream BitStream;
typedef struct Tok {
    u8 a;
    u8 b;
} Tok;

extern "C" {
extern Tok data_02134e20;
s32 func_0203d368(BitStream *bs, s32 n);
u8 func_0203d3c0(BitStream *bs, s32 n);
s32 func_0203d40c(BitStream *bs);
u32 func_020abf6c(BitStream *bs);
void func_020aba0c(BitStream *bs, Tok *p, s32 *count);
}

static inline Tok *Fill(Tok *p, u32 n) {
    Tok z = data_02134e20;
    u32 i;
    for (i = 0; i < n; i++) {
        *p++ = z;
    }
    return p;
}

void func_020aba0c(BitStream *bs, Tok *p, s32 *count) {
    Tok *end;
    u32 n;
    s32 v;

    *count = func_0203d368(bs, 16);
    end    = p + *count;
    n      = 0;
    v      = func_0203d3c0(bs, 5);
    while (v == 31) {
        n += 31;
        v = func_0203d3c0(bs, 5);
    }
    n += v;
    p = Fill(p, n);
    if (p == end) {
        return;
    }
    do {
        v = func_0203d3c0(bs, 4);
        if (v == 14) {
            if (func_0203d40c(bs) == 0) {
                p->a = 2;
                p->b = 0;
                p++;
            } else {
                p->a = 3;
                p->b = 0;
                p++;
            }
        } else if (v == 15) {
            p->a = 9;
            p->b = 0;
            p++;
        } else {
            p->a = 1;
            p->b = v;
            p++;
        }
        p = Fill(p, func_020abf6c(bs));
        if (p > end) {
            return;
        }
    } while (p != end);
}
