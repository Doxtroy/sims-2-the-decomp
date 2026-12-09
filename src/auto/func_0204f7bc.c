/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct {
    s16 x, y;
} Pt;

typedef struct {
    s16 x, y;
    s16 w, h;
    s16 cw, ch;
    s16 nx, ny;
} Grid;

static inline void CP_SetDiv32_32(u32 numer, u32 denom) {
    *(volatile u16 *) 0x04000280 = 0;
    *(volatile u32 *) 0x04000290 = numer;
    *(volatile u64 *) 0x04000298 = denom;
}

static inline void CP_WaitDiv(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
}

static inline s32 CP_GetDivResult32(void) {
    return *(volatile s32 *) 0x040002A0;
}

static inline s32 CP_GetDivRemainder32(void) {
    return *(volatile s32 *) 0x040002A8;
}

static inline s32 Div(s32 a, s32 b) {
    CP_SetDiv32_32(a, b);
    CP_WaitDiv();
    return CP_GetDivResult32();
}

static inline s32 Mod(s32 a, s32 b) {
    CP_SetDiv32_32(a, b);
    CP_WaitDiv();
    return CP_GetDivRemainder32();
}

s32 func_0204f7bc(void *arg0, Pt p, Grid *g, Pt *out) {
    s16 d;
    s16 r;

    d      = p.x - g->x;
    out->x = Div(d, g->cw);
    r      = Mod(d, g->cw);
    if (r < 0 || r >= g->w || out->x >= g->nx) {
        out->x = -1;
    }
    d      = p.y - g->y;
    out->y = Div(d, g->ch);
    r      = Mod(d, g->ch);
    if (r < 0 || r >= g->h || out->y >= g->ny) {
        out->y = -1;
    }
    if (out->x >= 0 && out->y >= 0) {
        return 1;
    }
    out->x = -1;
    out->y = -1;
    return 0;
}
