/* compiler: 1.2/sp2p3 -pragma "opt_dead_assignments off" */
#include "m2c.h"

typedef struct {
    u8 pad0[0x8e0];
    u16 phase;
} Obj;

u16 *func_0204456c(s32);
void func_0203f05c(u16 *, s32, s32);

/* RGB555 blend: from + (to - from) * t, t in 16.16 */
static inline u16 MixColor(const u16 *from, const u16 *to, s32 t) {
    s32 r = (*from & 0x1f) + ((t * ((*to & 0x1f) - (*from & 0x1f))) >> 16);
    s32 g = ((*from & 0x3e0) >> 5) + ((t * (((*to & 0x3e0) >> 5) - ((*from & 0x3e0) >> 5))) >> 16);
    s32 b = ((*from & 0x7c00) >> 10) + ((t * (((*to & 0x7c00) >> 10) - ((*from & 0x7c00) >> 10))) >> 16);
    return (r & 0x1f) | ((g << 5) & 0x3e0) | ((b << 10) & 0x7c00);
}

void func_020a58c4(Obj *o) {
    s32 scale;
    u16 *pal;
    s32 i;
    u16 col;

    scale = (((o->phase & 3) + 1) << 16) / 4;
    pal   = func_0204456c(0x13ce);
    for (i = 0; i < 2; i++) {
        col = MixColor(&pal[i + 1], &pal[i + 0x11], scale);
        func_0203f05c(&col, i + 0x51, 1);
    }
}
