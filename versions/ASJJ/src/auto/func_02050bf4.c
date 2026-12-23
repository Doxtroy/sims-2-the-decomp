/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Font {
    u8 pad0[8];
    u8 height;
    u8 pad9;
    u16 first;
    u16 last;
    u8 padE[2];
    u32 *offsets;
    u8 *widths;
    u32 *breaks;
    u8 *data;
} Font;

typedef struct Ctx {
    u8 pad0[8];
    Font *small;
    Font *big;
    s32 color;
    s32 fill;
    s32 attr;
    u8 pad1c[4];
    u16 *map;
    u8 pad24[4];
    u8 *tiles;
    u32 tileSize;
    s32 mode;
    u8 pad34[8];
    s32 dirty;
    s32 colorMode;
} Ctx;

extern s32 data_027e0000;
extern Ctx data_0213d698[];
extern u8 data_0213d7a8[][0x40];

void func_02050868(u8 *);
void func_020507a0(u8 *, s32, u16 *, u8 *, s32);

s32 func_02050bf4(s32 pos, s32 x, s32 y, u8 *s) {
    s32 inMacro;
    u32 c;
    u8 *out;
    s32 depth;
    u8 *data;
    u32 pattern;
    s32 w;
    s32 rows;
    s32 px;
    u16 *map;
    u8 *tiles;
    Font *f;
    s32 fill;
    s32 row;
    u8 buf[0x100];
    u8 *dst;
    s32 n;
    s32 idx;
    s32 shift;
    s32 last;
    u32 words;
    Font *big;
    s32 color;
    u32 *src;
    Font *small;
    u8 *stack[4];
    s32 m;
    u8 *out2;
    u16 *cell;
    s32 row2;
    u16 *cell2;

    big   = data_0213d698[data_027e0000].big;
    small = data_0213d698[data_027e0000].small;
    depth = 0;
    last  = 0;
    cell  = data_0213d698[data_027e0000].map + (x / 8 + (y / 8) * 32);
    map   = cell;
    tiles = data_0213d698[data_027e0000].tiles;
    color = data_0213d698[data_027e0000].color;
    x &= 7;
    if (big->height > small->height) {
        rows = ((y & 7) + big->height + 7) >> 3;
    } else {
        rows = ((y & 7) + small->height + 7) >> 3;
    }
    fill = data_0213d698[data_027e0000].fill;
    if (fill == -1) {
        out = buf;
        row = rows;
        while (row--) {
            src   = (u32 *) (tiles + (*cell & 0x3ff) * data_0213d698[data_027e0000].tileSize);
            words = data_0213d698[data_027e0000].tileSize >> 2;
            while (words--) {
                *(u32 *) out = *src++;
                out += 4;
            }
            if (*cell & 0x400) {
                func_02050868(out - data_0213d698[data_027e0000].tileSize);
            }
            cell += 0x20;
        }
    } else {
        out = buf;
        if (data_0213d698[data_027e0000].mode == 1) {
            pattern = fill + (fill << 24) + (fill << 16) + (fill << 8);
            words   = rows << 4;
        } else {
            pattern = fill & 0xf;
            pattern += pattern << 4;
            pattern += pattern << 8;
            pattern += pattern << 16;
            words = rows << 3;
        }
        while (words--) {
            *(u32 *) out = pattern;
            out += 4;
        }
    }
    inMacro = 0;
    while ((c = *s) != 0 || inMacro != 0) {
        if (inMacro != 0 && c == 0) {
            s = stack[--depth];
            if (depth == 0) {
                inMacro = 0;
            }
            c = *s;
            if (c == 0) {
                break;
            }
        }
        if (depth < 4 && c == 0x40) {
            stack[depth] = s + 1;
            if (data_0213d7a8[s[1] - 0x31][0] != 0) {
                s       = data_0213d7a8[s[1] - 0x31];
                inMacro = 1;
                stack[depth]++;
                depth++;
            } else {
                s += 2;
                continue;
            }
        }
        c = *s;
        if (c < 0xf0) {
            f   = small;
            idx = c - f->first;
        } else {
            c   = (u16) (c << 8) | *++s;
            f   = big;
            idx = c - f->first;
        }
        if (idx < 0 || idx > f->last - f->first) {
            idx = 1;
        }
        data  = f->data + f->offsets[idx];
        shift = 0;
        w     = f->widths[idx];
        while (w--) {
            if (data_0213d698[data_027e0000].mode == 1) {
                dst = buf + (y & 7) * 8 + x;
                n   = f->height;
                while (n--) {
                    if (shift == 8) {
                        data++;
                        shift = 0;
                    }
                    px = (*data >> shift) & 0xf;
                    if (px != 0) {
                        m = data_0213d698[data_027e0000].colorMode;
                        if (m == 0) {
                            last = px;
                        } else if (m == 1) {
                            last = 0;
                        }
                        *dst = last + color;
                    }
                    dst += 8;
                    shift += 4;
                }
            } else {
                dst = &buf[(x + (y & 7) * 8) / 2];
                n   = f->height;
                while (n--) {
                    if (shift == 8) {
                        data++;
                        shift = 0;
                    }
                    px = (*data >> shift) & 0xf;
                    if (px != 0) {
                        m = data_0213d698[data_027e0000].colorMode;
                        if (m == 0) {
                            last = px;
                        } else if (m == 1) {
                            last = 0;
                        }
                        if ((x & 1) == 0) {
                            *dst = (*dst & 0xf0) | (last + color);
                        } else {
                            *dst = (*dst & 0xf) | ((last + color) << 4);
                        }
                    }
                    dst += 4;
                    shift += 4;
                }
            }
            x++;
            if (x == 8) {
                x = 0;
                func_020507a0(buf, rows, map, tiles, pos);
                pos += rows;
                map++;
                if (data_0213d698[data_027e0000].fill == -1) {
                    cell2 = map;
                    out2  = buf;
                    row2  = rows;
                    while (row2--) {
                        src   = (u32 *) (tiles + (*cell2 & 0x3ff) * data_0213d698[data_027e0000].tileSize);
                        words = data_0213d698[data_027e0000].tileSize >> 2;
                        while (words--) {
                            *(u32 *) out2 = *src++;
                            out2 += 4;
                        }
                        if (*cell2 & 0x400) {
                            func_02050868(out2 - data_0213d698[data_027e0000].tileSize);
                        }
                        cell2 += 0x20;
                    }
                } else {
                    fill = data_0213d698[data_027e0000].fill;
                    out  = buf;
                    if (data_0213d698[data_027e0000].mode == 1) {
                        pattern = fill + (fill << 24) + (fill << 16) + (fill << 8);
                        words   = rows << 4;
                    } else {
                        pattern = fill & 0xf;
                        pattern += pattern << 4;
                        pattern += pattern << 8;
                        pattern += pattern << 16;
                        words = rows << 3;
                    }
                    while (words--) {
                        *(u32 *) out = pattern;
                        out += 4;
                    }
                }
            }
        }
        s++;
    }
    if (x > 0) {
        func_020507a0(buf, rows, map, tiles, pos);
        pos += rows;
    }
    data_0213d698[data_027e0000].dirty = 1;
    return pos;
}
