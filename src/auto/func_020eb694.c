/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    u32 buf;
    u32 *p;
    u32 bits;
} BitStream;

void func_020eb694(s8 *coef, BitStream *bs, s32 count) {
    u8 list[64];
    u8 queue[132];
    s32 nList;
    s32 k;
    u32 *p;
    u32 w;
    u8 n;
    u32 buf;
    u32 bits;
    s32 base;
    u32 lvl;
    u8 *head;
    u8 *tail;
    s32 j;
    u8 *q;
    u32 c;

    bits = bs->bits;
    buf  = bs->buf;
    p    = bs->p;
    k    = 0;
    if (bits < 3) {
        w    = *p;
        n    = (buf | (w << bits)) & 7;
        buf  = w >> (3 - bits);
        bits = bits + 32 - 3;
        p++;
    } else {
        n = buf & 7;
        buf >>= 3;
        bits -= 3;
    }
    head    = &queue[68];
    head[0] = 0x10;
    head[1] = 0x60;
    head[2] = 0xB0;
    head[3] = 0x02;
    tail    = head + 4;
    base    = 1 << (s32) ((u8 *) 0 + n);
    nList   = 0;
    for (lvl = n + 1; lvl != 0; lvl--) {
        for (j = 0; j < nList; j++) {
            if (bits == 0) {
                w    = *p++;
                bits = 31;
                buf  = w >> 1;
            } else {
                w = buf;
                buf >>= 1;
                bits--;
            }
            if (w & 1) {
                coef[list[j]] += (coef[list[j]] < 0) ? -base : base;
                if (k++ == count) {
                    goto done;
                }
            }
        }
        for (q = head; q < tail;) {
            c = *q;
            if (c == 0) {
                goto next;
            }
            if (bits == 0) {
                w    = *p++;
                bits = 31;
                buf  = w >> 1;
            } else {
                w = buf;
                buf >>= 1;
                bits--;
            }
            if ((w & 1) == 0) {
                goto next;
            }
            switch (c & 3) {
                case 0:
                    c >>= 2;
                    *q = ((c + 4) << 2) + 1;
                    goto children;
                case 1:
                    *q = (c & ~3) + 2;
                    c >>= 2;
                    *tail++ = ((c + 4) << 2) + 2;
                    *tail++ = ((c + 8) << 2) + 2;
                    *tail++ = ((c + 12) << 2) + 2;
                    continue;
                case 2:
                    *q++ = 0;
                    c >>= 2;
                children:
                    if (bits == 0) {
                        w    = *p++;
                        bits = 31;
                        buf  = w >> 1;
                    } else {
                        w = buf;
                        buf >>= 1;
                        bits--;
                    }
                    if (w & 1) {
                        *--head = (c << 2) + 3;
                    } else {
                        list[nList++] = c;
                        if (bits == 0) {
                            w    = *p++;
                            bits = 31;
                            buf  = w >> 1;
                        } else {
                            w = buf;
                            buf >>= 1;
                            bits--;
                        }
                        coef[c] = (w & 1) ? -base : base;
                        if (k++ == count) {
                            goto done;
                        }
                    }
                    if (bits == 0) {
                        w    = *p++;
                        bits = 31;
                        buf  = w >> 1;
                    } else {
                        w = buf;
                        buf >>= 1;
                        bits--;
                    }
                    if (w & 1) {
                        *--head = ((c + 1) << 2) + 3;
                    } else {
                        list[nList++] = c + 1;
                        if (bits == 0) {
                            w    = *p++;
                            bits = 31;
                            buf  = w >> 1;
                        } else {
                            w = buf;
                            buf >>= 1;
                            bits--;
                        }
                        coef[(s32) (c + 1)] = (w & 1) ? -base : base;
                        if (k++ == count) {
                            goto done;
                        }
                    }
                    if (bits == 0) {
                        w    = *p++;
                        bits = 31;
                        buf  = w >> 1;
                    } else {
                        w = buf;
                        buf >>= 1;
                        bits--;
                    }
                    if (w & 1) {
                        *--head = ((c + 2) << 2) + 3;
                    } else {
                        list[nList++] = c + 2;
                        if (bits == 0) {
                            w    = *p++;
                            bits = 31;
                            buf  = w >> 1;
                        } else {
                            w = buf;
                            buf >>= 1;
                            bits--;
                        }
                        coef[(s32) (c + 2)] = (w & 1) ? -base : base;
                        if (k++ == count) {
                            goto done;
                        }
                    }
                    if (bits == 0) {
                        w    = *p++;
                        bits = 31;
                        buf  = w >> 1;
                    } else {
                        w = buf;
                        buf >>= 1;
                        bits--;
                    }
                    if (w & 1) {
                        *--head = ((c + 3) << 2) + 3;
                    } else {
                        list[nList++] = c + 3;
                        if (bits == 0) {
                            w    = *p++;
                            bits = 31;
                            buf  = w >> 1;
                        } else {
                            w = buf;
                            buf >>= 1;
                            bits--;
                        }
                        coef[(s32) (c + 3)] = (w & 1) ? -base : base;
                        if (k++ == count) {
                            goto done;
                        }
                    }
                    continue;
                case 3:
                    list[nList++] = c >> 2;
                    if (bits == 0) {
                        w    = *p++;
                        bits = 31;
                        buf  = w >> 1;
                    } else {
                        w = buf;
                        buf >>= 1;
                        bits--;
                    }
                    coef[c >> 2] = (w & 1) ? -base : base;
                    if (k++ == count) {
                        goto done;
                    }
                    *q = 0;
                    break;
            }
        next:
            q++;
        }
        base >>= 1;
    }
done:
    bs->p    = p;
    bs->buf  = buf;
    bs->bits = bits;
}
