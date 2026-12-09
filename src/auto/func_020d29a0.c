/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 p5[0x1a];
    u8 lo : 4;
    u8 hi : 4;
    u8 p20[2];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    u8 p0[0x14];
    u8 *ptr;
    u8 p18[0xe];
    u8 f26;
    u8 p27[0x15];
    C ch[0x40];
} G;

extern G *data_021424d4;

void func_020d19c0(u8);
void func_020d23a4(u8);
void func_020d2720(u8, u8);

void func_020d29a0(void) {
    s32 i;
    u8 c;
    s32 idx;
    C *e;
    s32 skip;
    s32 note;
    s32 k;
    u8 d2;
    s32 d3;
    s32 d4;
    s32 lo;
    u8 v;

    for (i = data_021424d4->f26 - 1; i >= 0; i--) {
        data_021424d4->ch[i].f22 = 0;
    }
    while (*data_021424d4->ptr != 0) {
        note = 0xff;
        k    = 0xff;
        d2   = 0xff;
        d3   = 0xff;
        d4   = 0xff;
        skip = 0;
        c    = *data_021424d4->ptr++;
        idx  = c;
        idx &= 0x3f;
        e = &data_021424d4->ch[idx];
        switch ((u32) c >> 6) {
            case 0:
                break;
            case 1:
                d2 = *data_021424d4->ptr++;
                break;
            case 2:
                note = *data_021424d4->ptr++;
                if (*data_021424d4->ptr != 0) {
                    k = *data_021424d4->ptr;
                }
                data_021424d4->ptr++;
                if (note & 0x80) {
                    d2 = *data_021424d4->ptr++;
                    note &= 0x7f;
                }
                break;
            case 3:
                d3 = *data_021424d4->ptr++;
                d4 = *data_021424d4->ptr++;
                if (d3 & 0x20) {
                    note = *data_021424d4->ptr++;
                }
                if (d3 & 0x40) {
                    k = *data_021424d4->ptr++;
                }
                if (d3 & 0x80) {
                    d2 = *data_021424d4->ptr++;
                }
                d3 &= 0x1f;
                break;
        }
        if (k != 0xff) {
            e->f1 = k;
            e->f22 |= 2;
        }
        if (note != 0xff) {
            e->f0 = note;
            e->f22 |= 1;
        }
        if (d2 != 0xff) {
            e->f2 = d2;
            e->f22 |= 4;
        }
        if (d3 != 0xff) {
            e->f3 = d3;
            e->f4 = d4;
            e->f22 |= 8;
        }
        if ((e->f22 & 8) && e->f3 == 0x13) {
            v = e->f4;
            if ((v >> 4) == 0xd) {
                lo = v & 0xf;
                if (lo == 0) {
                    e->f4 = v | e->hi;
                } else {
                    e->hi = lo;
                }
                if (e->f4 & 0xf) {
                    e->f22 |= 0x10;
                    skip = 1;
                }
            }
        }
        if (skip == 0) {
            func_020d2720(idx, (d3 == 7 || (d2 >= 0xc1 && d2 <= 0xca)) ? 1 : 0);
            func_020d23a4(idx);
            func_020d19c0(idx);
        }
    }
    data_021424d4->ptr++;
}
