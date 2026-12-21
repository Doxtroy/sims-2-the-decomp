/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02046384(u8 *a, s32 b, s32 c);
void func_020462cc(u8 *a, u8 *b, u32 c);
void func_02001394(u8 *a, u8 *b, u32 c, u8 *d, u8 *e);
void func_020015f8(u8 *a, u8 *b, u32 c, u8 *d, u8 *e);
void func_020d809c(u8 *a, u8 *b, u32 c, u8 *d, u8 *e);
void func_020d7f84(u8 *a, u8 *b, u32 c, u8 *d, u8 *e);

typedef struct {
    u8 *data;
    u32 pos;
    u32 size;
    s16 buf[16];
    u8 mode;
} Ring;

void func_020d7afc(u8 *arg0, Ring *arg1, u32 arg2) {
    // DECL-BEGIN
    u32 r11;
    u32 i;
    u32 c;
    u32 r8;
    u32 size;
    u32 st;
    s32 r9;
    u32 k;
    u32 pos;
    u8 *t7;
    // DECL-END
    u8 *src;
    u32 rest;
    s32 fr[8];
    u8 *buf = (u8 *) &fr[0];

    r9 = (arg1->mode == 1) ? 2 : 1;
    func_02046384(buf, 0, 0x20);
    if (arg0[0] < 2) {
        r8 = 0x10;
    } else if (arg0[0] < 7) {
        r8 = 3;
    }
    pos  = arg1->pos;
    src  = arg1->data + pos * r9;
    size = arg1->size;
    if (pos + arg2 >= size) {
        r11       = size - pos;
        arg1->pos = 0;
        rest      = arg2 - r11;
    } else {
        arg1->pos = pos + arg2;
        r11       = arg2;
        rest      = 0;
    }
    if (arg2 < r8) {
        if (arg1->mode == 1) {
            s16 *p = (s16 *) fr;
            c      = r8 - arg2;
            i      = 0;
            if (c != 0) {
                do {
                    *p++ = arg1->buf[arg2 + i];
                    i++;
                } while (i < c);
            }
            t7  = (u8 *) p;
            st  = (arg1->mode == 1) ? 2 : 1;
            pos = arg1->pos;
            if (pos == 0) {
                func_020462cc(t7, arg1->data + st * (arg1->size - arg2), arg2 * st);
            } else if (pos < arg2) {
                func_020462cc(t7, arg1->data + st * (arg1->size + pos - arg2), st * (arg2 - pos));
                k = arg1->pos;
                func_020462cc(t7 + st * (arg2 - k), arg1->data, k * st);
            } else {
                func_020462cc(t7, arg1->data + st * (pos - arg2), arg2 * st);
            }
        } else {
            s8 *p = (s8 *) fr;
            c     = r8 - arg2;
            i     = 0;
            if (c != 0) {
                u8 *q = (u8 *) arg1 + arg2;
                do {
                    *p++ = ((s8 *) (q + i))[12];
                    i++;
                } while (i < c);
            }
            t7  = (u8 *) p;
            st  = (arg1->mode == 1) ? 2 : 1;
            pos = arg1->pos;
            if (pos == 0) {
                func_020462cc(t7, arg1->data + st * (arg1->size - arg2), arg2 * st);
            } else if (pos < arg2) {
                func_020462cc(t7, arg1->data + st * (arg1->size + pos - arg2), st * (arg2 - pos));
                k = arg1->pos;
                func_020462cc(t7 + st * (arg2 - k), arg1->data, k * st);
            } else {
                func_020462cc(t7, arg1->data + st * (pos - arg2), arg2 * st);
            }
        }
    } else {
        st  = (arg1->mode == 1) ? 2 : 1;
        pos = arg1->pos;
        if (pos == 0) {
            func_020462cc(buf, arg1->data + st * (arg1->size - r8), r8 * st);
        } else if (pos < r8) {
            func_020462cc(buf, arg1->data + st * (arg1->size + pos - r8), st * (r8 - pos));
            k = arg1->pos;
            func_020462cc((u8 *) fr + st * (r8 - k), arg1->data, k * st);
        } else {
            func_020462cc(buf, arg1->data + st * (pos - r8), r8 * st);
        }
    }
    if (arg0[0] < 2) {
        if (arg1->mode == 1) {
            func_02001394(src, src, r11, arg0 + 0xc, (u8 *) arg1->buf);
        } else {
            func_020015f8(src, src, r11, arg0 + 0xc, (u8 *) arg1->buf);
        }
    } else {
        if (arg1->mode == 1) {
            func_020d809c(src, src, r11, arg0 + 0xc, (u8 *) arg1->buf);
        } else {
            func_020d7f84(src, src, r11, arg0 + 0xc, (u8 *) arg1->buf);
        }
    }
    func_020462cc((u8 *) arg1->buf, buf, r8 * r9);
    if (arg0[0] >= 3 && arg0[0] < 7) {
        u8 *d;
        st  = (arg1->mode == 1) ? 2 : 1;
        pos = arg1->pos;
        if (pos == 0) {
            func_020462cc((u8 *) arg1->buf + 3 * r9, arg1->data + st * (arg1->size - 2), st * 2);
        } else if (pos < 2) {
            d = (u8 *) arg1->buf + 3 * r9;
            func_020462cc(d, arg1->data + st * (arg1->size + pos - 2), st * (2 - pos));
            k = arg1->pos;
            func_020462cc(d + st * (2 - k), arg1->data, k * st);
        } else {
            func_020462cc((u8 *) arg1->buf + 3 * r9, arg1->data + st * (pos - 2), st * 2);
        }
    }
    if (rest != 0) {
        func_020d7afc(arg0, arg1, rest);
    }
}
