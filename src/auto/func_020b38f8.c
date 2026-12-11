/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 cell[0x20][0x30];
    s32 color;
    u8 key;
} G;

s32 func_020b38f8(G *g) {
    s32 r = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    for (i = 1; i < 0x20; i++) {
        if (g->key == g->cell[i][0] && g->cell[(u32) (i - 1)][0] == 0) {
            g->cell[i][0] = 0;
            r             = 1;
        }
    }
    for (j = 0x1e; j >= 0; j--) {
        if (g->key == g->cell[j][0x2f] && g->cell[(u32) (j + 1)][0x2f] == 0) {
            g->cell[j][0x2f] = 0;
            r                = 1;
        }
    }
    for (k = 1; k < 0x30; k++) {
        if (g->key == g->cell[0][k] && g->cell[0][(u32) (k - 1)] == 0) {
            g->cell[0][k] = 0;
            r             = 1;
        }
    }
    for (l = 0x2e; l >= 0; l--) {
        if (g->key == g->cell[0x1f][l] && g->cell[0x1f][(u32) (l + 1)] == 0) {
            g->cell[0x1f][l] = 0;
            r                = 1;
        }
    }
    return r;
}
