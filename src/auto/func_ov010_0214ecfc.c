/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 cards[0xe];
    u8 n;
    u8 pad[0x2c - 0xf];
} Hand;
typedef struct {
    u8 cards[7];
    u8 flags;
    u8 pad[0x28 - 8];
} Row;
typedef struct {
    u8 pad0[0x48];
    Hand hands[4];
    u8 padh[0x154 - 0x48 - 0xb0];
    Row rows[2];
    u8 pad1[0x1b4 - 0x154 - 0x50];
    u8 *p1b4;
    u8 pad2[0x1e6 - 0x1b8];
    u8 sel;
} Game;

static inline s32 Rank(s32 c) {
    if (c >= 0x30 && c <= 0x31) {
        return 0;
    }
    return c % 8 + 1;
}

s32 func_ov010_0214ecfc(Game *g, s32 player, s32 *out) {
    s32 min;
    s32 c;
    s32 suit;
    s32 n;
    s32 v;
    s32 i;
    s32 best;
    s32 sel;
    s32 r;

    n    = g->hands[player].n;
    best = 0x36;
    sel  = g->sel;
    if (n == 0) {
        v = 4;
    } else {
        v = Rank(g->hands[player].cards[(u32) (n - 1)]);
    }
    min = v;
    i   = 0;
    do {
        c = g->rows[sel].cards[i];
        if (c < 0x30) {
            suit = c / 8;
            r    = Rank(c);
            if (suit == player && v >= 4) {
                if (r < min) {
                    min  = r;
                    best = c;
                    *out = i;
                }
            }
        } else if (c < 0x34 && (c < 0x32 || n > 0) && v > 0 && !(g->rows[sel].flags & 2)) {
            g->p1b4[0x9e] = player;
            *out          = i;
            best          = c;
            g->rows[sel].flags |= 2;
            break;
        }
        i++;
    } while (i < 5);
    return best;
}
