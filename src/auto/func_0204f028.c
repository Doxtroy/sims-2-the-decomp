/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[8];
    s32 stride;   /* 0x08 */
    s32 bpe;      /* 0x0c */
    u8 pad10[4];
    u8 *screen;   /* 0x14 */
    u8 pad18[0xc];
    u8 flag;      /* 0x24 */
    u8 pad25[3];
    u16 *map;     /* 0x28 */
    s32 mapH;     /* 0x2c */
    s32 mapW;     /* 0x30 */
    u8 pad34[4];
    s32 tileAdd;  /* 0x38 */
    s32 fill;     /* 0x3c */
} BgLayer;

extern void func_02046384(void *p, s32 v, s32 n);

void func_0204f028(BgLayer *o, s32 y, s32 n, s32 x, s32 w) {
    s32 cx;
    s32 cw;
    s32 step;
    s32 end;
    s32 i;
    u8 *row;
    s32 off;
    s32 cnt;
    u16 *src;

    cx = x;
    if (o->flag == 0) {
        cw   = w;
        step = 1;
    } else {
        w += w & 1;
        cx   = x & ~1;
        cw   = w >> 1;
        step = 2;
    }
    end = y + n;
    for (; y < end; y++) {
        if (y < 0 || y >= o->mapH) {
            func_02046384(o->screen + (y & 0x1f) * o->stride, o->fill, w * o->bpe);
        } else {
            row = o->screen + (y & 0x1f) * o->stride;
            off = (cx & 0x1f) * o->bpe;
            i   = cx;
            cnt = cw;
            while (i < 0 && cnt-- > 0) {
                *(u16 *) (row + off) = 0;
                off                  = (off + 2) & (o->stride - 1);
                i += step;
            }
            src = (u16 *) ((u8 *) o->map + (y * o->mapW + i) * o->bpe);
            while (i < o->mapW && cnt-- > 0) {
                *(u16 *) (row + off) = *src++ + o->tileAdd;
                off                  = (off + 2) & (o->stride - 1);
                i += step;
            }
            while (i >= o->mapW && cnt-- > 0) {
                *(u16 *) (row + off) = 0;
                off                  = (off + 2) & (o->stride - 1);
            }
        }
    }
}
