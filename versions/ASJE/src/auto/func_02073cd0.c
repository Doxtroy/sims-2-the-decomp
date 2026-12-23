/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Cell {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Cell;

typedef struct Row {
    Cell cell[14];
    s32 v[7];
    s32 n;
} Row;

typedef struct Obj {
    Row rows[6];
    s32 f210[2];
    s32 f218[2];
    s32 f220[33];
    u8 f2a4[33];
    u8 f2c5;
    u8 f2c6;
    u8 f2c7;
    s32 f2c8;
    s32 f2cc;
    s32 f2d0;
    s32 f2d4;
    u8 f2d8;
    u8 f2d9;
    u8 pad2da[2];
    s32 f2dc;
    s32 f2e0;
    u8 pad2e4[0x31C - 0x2E4];
    u16 f31c[13];
    u8 f336;
    u8 f337;
} Obj;

extern const Cell data_0211f894;
extern const Cell data_0211f934[6][6];

static inline void SetCell(Cell *dst, const Cell *src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}

void func_02073cd0(Obj *o) {
    s32 cell;
    s32 k;
    s32 row;
    s32 i;
    s32 set;
    s32 m;

    for (row = 0; row < 6; row++) {
        Row *r = &o->rows[row];

        for (i = 0; i < 14; i++) {
            SetCell(&r->cell[i], &data_0211f894);
        }
        for (k = 0; k < 7; k++) {
            r->v[k] = 0;
        }
        r->n = 0;
    }
    o->f31c[0]  = 0xE2;
    o->f31c[1]  = 0xB9;
    o->f31c[2]  = 0xE0;
    o->f31c[3]  = 0xEE;
    o->f31c[4]  = 0xE7;
    o->f31c[5]  = 0xEF;
    o->f31c[6]  = 0xE8;
    o->f31c[7]  = 0xED;
    o->f31c[8]  = 0xE5;
    o->f31c[9]  = 0x9B;
    o->f31c[10] = 0xE6;
    o->f31c[11] = 0xA1;
    o->f31c[12] = 0x1A1;
    {
        Row *r              = o->rows;
        const Cell(*src)[6] = data_0211f934;

        for (set = 0; set < 6; set++, r++, src++) {
            for (cell = 0; cell < 6; cell++) {
                SetCell(&r->cell[cell], &(*src)[cell]);
            }
            for (k = 1; k < 7; k++) {
                r->v[k] = 1;
            }
            r->v[0] = 0;
            r->n    = 6;
        }
    }
    for (m = 0; m < 2; m++) {
        o->f210[m] = 0;
    }
    for (row = 0; row < 2; row++) {
        o->f218[row] = 0;
    }
    for (i = 0; i < 33; i++) {
        o->f220[i] = 0x80000000;
        o->f2a4[i] = 0x2A;
    }
    o->f2e0 = -1;
    o->f2c5 = 0;
    o->f2c6 = 0xFF;
    o->f2c7 = 0xFF;
    o->f2c8 = 0;
    o->f2cc = 0x80000000;
    o->f2d0 = 0;
    o->f2d4 = 0x80000000;
    o->f2dc = 0x80000000;
    o->f336 = 0x21;
    o->f337 = 0x58;
    o->f2d8 = 0xD;
    o->f2d9 = 0;
}
