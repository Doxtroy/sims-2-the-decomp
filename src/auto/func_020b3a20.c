/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 cells[32][48];
    u32 fill;
    u8 target;
} Grid;

s32 func_020b38f8(Grid *);

void func_020b3a20(Grid *g, s32 x, s32 y) {
    s32 changed2;
    s32 off;
    s32 changed;
    s32 j3;
    s32 off2;
    s32 i;
    s32 j2;
    s32 j;
    u8 *p2;
    u8 *p;

    g->cells[y][x] = 0;
    do {
        do {
            changed = 0;
            for (j = 1; j < 32; j++) {
                off = j * 48;
                for (p = (u8 *) g + off + 1; p < (u8 *) g + (off + 48); p++) {
                    if (*p == g->target && (p[-1] == 0 || p[-48] == 0)) {
                        changed = 1;
                        *p      = 0;
                    }
                }
            }
        } while (changed);
        changed2 = 0;
        for (j2 = 31; j2 > 0; j2--) {
            off2 = j2 * 48;
            for (p2 = (u8 *) g + off2 - 2; p2 >= (u8 *) g + (off2 - 48); p2--) {
                if (*p2 == g->target && (p2[1] == 0 || p2[48] == 0)) {
                    changed2 = 1;
                    *p2      = 0;
                }
            }
        }
    } while (changed2 || func_020b38f8(g));
    for (j3 = 0; j3 < 32; j3++) {
        for (i = 0; i < 48; i++) {
            if (g->cells[j3][i] == 0) {
                g->cells[j3][i] = g->fill;
            }
        }
    }
}
