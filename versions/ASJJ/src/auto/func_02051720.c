/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 id;
    u16 cnt;
    void *p4;
    u8 b8;
    u8 pad9;
    u16 first;
    u16 last;
    u8 e;
    u8 padf;
    void *p10;
    u8 *widths;
    u32 *breaks; /* 2 bits per character: 2 = no line break before it, 1 = no break after the previous one either */
} Font;

typedef struct {
    u8 pad0[8];
    Font *latin;
    Font *kanji;
    u8 pad10[0x34];
} FontSet;

s32 func_020519a8(void *);
extern s32 data_027e0000;
extern FontSet data_0213d698[];
extern u8 data_0213d7a8[][0x40];

static inline s32 CharWidth(Font *f, u16 c) {
    s32 w = 0;
    if (c != 0) {
        s32 i = c - f->first;
        if (i >= 0 && i <= f->last - f->first) {
            w = f->widths[i];
        } else {
            w = f->widths[1];
        }
    }
    return w;
}

static inline s32 BreakFlag(Font *f, u16 c, s32 mask) {
    c -= f->first;
    return (f->breaks[c / 16] >> (c % 16 * 2)) & mask ? 1 : 0;
}

/* End of the first line of a text for a width of arg1: at a line feed, a space, a dash, or between two-byte characters
   that may be split. */
u8 *func_02051720(u8 *arg0, s32 arg1) {
    u8 *p;
    u8 *ret;
    u8 *hold;
    s32 total;
    u8 c;
    u16 k;
    Font *f;

    ret   = 0;
    p     = arg0;
    hold  = 0;
    total = 0;
    for (; (c = *p) != 0 && total <= arg1; p++) {
        if (c == 0xA) {
            ret = p;
            break;
        }
        if (c == 0x40) {
            p++;
            total += func_020519a8(data_0213d7a8[*p - 0x31]);
            if (total > arg1) {
                p--;
                ret = p;
                break;
            }
            continue;
        }
        if (c >= 0xF0) {
            k = p[1] | c << 8;
            f = data_0213d698[data_027e0000].kanji;
            total += CharWidth(f, k);
            if (BreakFlag(f, k, 2)) {
                hold = 0;
            } else if (BreakFlag(f, k, 1)) {
                if (hold == 0) {
                    ret  = p;
                    hold = p;
                }
            } else if (hold == 0) {
                ret = p;
            } else {
                hold = 0;
            }
            p++;
            continue;
        }
        if (c == 0x20 || c == 0x2D) {
            ret = p;
        }
        total += CharWidth(data_0213d698[data_027e0000].latin, c);
    }
    if (*p == 0 && total <= arg1) {
        ret = p;
    }
    return ret;
}
