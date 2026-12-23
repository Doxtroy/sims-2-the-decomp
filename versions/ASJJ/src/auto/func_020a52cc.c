/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Tok {
    u8 type;
    u8 arg;
} Tok;

typedef struct Hdr {
    u8 pad0[0x2e];
} Hdr;

typedef struct Obj {
    u8 pad0[8];
    s32 kind;
    u8 padC[0x8e0 - 0xc];
    Hdr cur;
    Hdr saved;
    u32 *bits;
    u8 pad940[0x94c - 0x940];
    Tok *text;
    u8 pad950[4];
    Tok *draw;
    u8 pad958[0xa4c - 0x958];
    u16 textLen;
    u16 drawLen;
    u8 padA50[2];
    u8 flags;
    u8 padA53[2];
    u8 mode;
    u8 padA56[6];
    u8 id;
    u8 padA5D[0xa6c - 0xa5d];
    u8 fA6C;
} Obj;

typedef struct Scr {
    u8 pad0[0xfc];
    u16 (*map)[32];
    u8 pad100[0x1d8 - 0x100];
} Scr;

extern s32 data_027e0000;
extern Scr data_02138f18[];

void func_020ac524(u32 *bs, Tok *p, s32 n, u32 id, Hdr *hdr);
void func_020abab4(u32 *bs, Tok *p, s32 n);
void func_020aa908(Obj *o, s32 mode, s32 arg);

void func_020d855c(void);

static inline void Lock(Obj *o) {
    if ((o->flags & 0x20) == 0) {
        o->flags |= 1;
    }
}

static inline void Unlock(Obj *o) {
    if (o->flags & 0x20) {
        return;
    }
    if (o->fA6C & 1) {
        o->flags &= ~8;
        o->flags |= 0x20;
        while ((o->flags & 8) == 0) {
            func_020d855c();
        }
        o->flags &= ~0x20;
        o->fA6C &= ~1;
    }
    o->flags &= ~1;
}

/* Encodes both token lists to the bit stream, drops trailing tokens while the stream is over its limit, then
 * draws the "space used" gauge (108 pixels, 4 per tile) in row 14 of the tile map. */
void func_020a52cc(Obj *o) {
    s32 fill;
    u32 limit;
    s32 size;
    s32 n;
    s32 i;
    s32 x;

    *o->bits = 0x80;
    if (o->textLen != 0 || o->drawLen != 0) {
        if (o->kind == 1) {
            size = 0x40;
        } else {
            size = 0x3e0;
            func_020ac524(o->bits, o->text, o->textLen, o->id, &o->saved);
        }
        func_020abab4(o->bits, o->draw, o->drawLen);
        limit = size * 8;
        fill  = *o->bits * 108 / (limit - 4);
        n     = o->textLen * 108 / 8128;
        if (n > fill) {
            fill = n;
        }
        n = o->drawLen * 108 / 16320;
        if (n > fill) {
            fill = n;
        }
        if (fill >= 108) {
            if (o->mode == 2) {
                Lock(o);
                func_020aa908(o, 10, 0);
                Unlock(o);
            }
            while (*o->bits > limit) {
                if (o->textLen != 0) {
                    o->textLen--;
                    if (o->textLen != 0) {
                        o->text[o->textLen - 1].type = 10;
                        o->text[o->textLen - 1].arg  = 0;
                    }
                }
                if (o->drawLen != 0) {
                    o->drawLen--;
                    if (o->drawLen != 0) {
                        o->draw[o->drawLen - 1].type = 10;
                        o->draw[o->drawLen - 1].arg  = 0;
                    }
                }
                *o->bits = 0x80;
                if (o->kind != 1) {
                    func_020ac524(o->bits, o->text, o->textLen, o->id, &o->saved);
                }
                func_020abab4(o->bits, o->draw, o->drawLen);
            }
        }
    } else {
        if (o->kind != 1) {
            func_020ac524(o->bits, o->text, o->textLen, o->id, &o->cur);
        }
        func_020abab4(o->bits, o->draw, o->drawLen);
        fill = 0;
    }

    x = 0;
    n = x++;

    data_02138f18[data_027e0000].map[14][4 + n] = data_02138f18[data_027e0000].map[24][fill < 3 ? fill : 3];
    for (i = (fill - 3) / 4; i > 0; i--) {
        data_02138f18[data_027e0000].map[14][4 + x++] = data_02138f18[data_027e0000].map[25][4];
    }
    if (fill == 108) {
        data_02138f18[data_027e0000].map[14][4 + x] = data_02138f18[data_027e0000].map[26][1];
        return;
    }
    if (fill >= 4 && fill < 107) {
        data_02138f18[data_027e0000].map[14][4 + x++] = data_02138f18[data_027e0000].map[25][(fill - 3) & 3];
    }
    while (x < 27) {
        data_02138f18[data_027e0000].map[14][4 + x++] = data_02138f18[data_027e0000].map[25][0];
    }
    data_02138f18[data_027e0000].map[14][4 + x] = data_02138f18[data_027e0000].map[26][0];
}
