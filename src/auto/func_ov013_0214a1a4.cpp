/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Pal {
    u8 pad[8];
};

struct U8Pair {
    u8 x;
    u8 y;
};

struct Spr {
    u8 *vt;
    u32 flags; /* 0x04 */
    u8 pad08[8];
    u32 f10;
    u32 f14;
    u8 pad18[0x50 - 0x18];
    Vec2 pos; /* 0x50 */
};

struct Obj;

struct Canvas {
    u8 *vt;
    u32 flags; /* 0x04 */
    u8 pad08[8];
    u32 f10;
    u32 f14;
    u8 pad18[0x50 - 0x18];
    Vec2 pos; /* 0x50 */
    u8 pad58[0x90 - 0x58];
    s32 f90;
    s32 f94;
    s32 f98;
    u8 grid[32][32]; /* 0x9c */
    u8 pad49c[4];
    s32 f4a0;
    u8 pad4a4[4];
    s32 f4a8;
    Obj *owner; /* 0x4ac */
};

struct Ent {
    s32 id;
    u8 pad[8];
};

struct Obj {
    u8 pad0[0x24];
    Ent ents[8];     /* 0x24 */
    Spr *sprs[8];    /* 0x84 */
    Canvas *canv[8]; /* 0xa4 */
    u8 padc4[0xe0 - 0xc4];
    s32 cur; /* 0xe0 */
};

extern "C" {
extern Pal *data_ov013_0214adc4[];
extern u16 *data_ov013_0214add0[];
extern Pal data_ov013_0214ae1c[];
extern U8Pair data_ov013_0214ae34[][8];
extern u8 data_ov013_0214afe0[];

void *func_0204688c(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02016708(void *, Pal *);
void func_02049c08(u16, u16 *);
void func_02017768(void *, u16);
void func_02017380(void *, Fx32, Fx32, Fx32, Fx32);

void func_ov013_0214a1a4(Obj *o) {
    u16 i;
    s32 j;
    s32 k;
    Spr *s;
    Canvas *c;

    for (i = 0; i < 8; i++) {
        s = (Spr *) func_0204688c(0x74, 0, 4);
        if (s != NULL) {
            s = func_020170c4(s, 0);
        }
        o->sprs[i] = s;
        func_02016708(o->sprs[i], &data_ov013_0214adc4[o->cur][o->ents[i].id]);
        o->sprs[i]->pos.x = Fx32(data_ov013_0214ae34[o->cur][i].x << 12);
        o->sprs[i]->pos.y = Fx32(data_ov013_0214ae34[o->cur][i].y << 12);
        o->sprs[i]->flags |= 0x200009;
        o->sprs[i]->f14 = (o->sprs[i]->f14 & ~0xc00) | 0x800;
        o->sprs[i]->f14 = (o->sprs[i]->f14 & ~0xf000) | ((i & 0xf) << 12);
        func_02049c08(i, &data_ov013_0214add0[o->cur][o->ents[i].id]);
        c = (Canvas *) func_0204688c(0x4b0, 0, 4);
        if (c != NULL) {
            func_02017768(c, i);
            c->vt    = data_ov013_0214afe0;
            c->f90   = 0;
            c->f94   = 0;
            c->owner = o;
            c->f14   = (c->f14 & ~0xf000) | 0x8000;
            c->f14   = (c->f14 & ~0xc00) | 0x400;
            c->f10 &= ~0xc00;
            c->f10 &= ~0x2000;
            func_02016708(c, &data_ov013_0214ae1c[o->cur]);
            c->flags |= 1;
            c->f98 = 0x400;
            for (j = 0; j < 32; j++) {
                for (k = 0; k < 32; k++) {
                    c->grid[j][k] = 1;
                }
            }
            c->f4a0 = 0;
            c->f4a8 = -1;
        }
        o->canv[i] = c;
        c->pos     = o->sprs[i]->pos;
        func_02017380(c, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
    }
}
}
