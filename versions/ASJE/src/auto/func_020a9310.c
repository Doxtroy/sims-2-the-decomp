/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *pat[4];
    u8 *empty;
} Trk;
typedef struct {
    u8 pad[8];
    u8 *order;
    u8 **tbl;
} G;
extern G *data_02142394;

void *func_02046808(s32, s32, s32);
void func_020ab5f8(u8 **, u8, u8, u8, s32, u8, u8);
void func_020ab888(u8 **, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
void func_02046254(void *, void *, u32);
void func_020467a4(void *);

void func_020a9310(Trk **arg0, s32 arg1) {
    s32 i;
    u8 *buf;
    s32 k;
    u32 n;
    u32 j;
    u32 size;
    s32 skip;
    u8 cnt;
    u8 a, b, c, d, e, f;
    u8 *p;
    u8 *src;
    u8 *dst;

    *arg0          = func_02046808(0x14, 3, 4);
    (*arg0)->empty = func_02046808(0x50, 3, 4);
    p              = (*arg0)->empty;
    *p++           = 0xf;
    for (i = 0; i < 0x11; i++) {
        *p++ = 0;
        func_020ab5f8(&p, 0x2a, 0xff, 0xff, 0xff, 0x1a, 0);
    }
    if (arg1) {
        for (i = 0; i < 4; i++) {
            (*arg0)->pat[i] = 0;
        }
        return;
    }
    buf = func_02046808(0x10000, 3, 4);
    for (k = 0; k < 4; k++) {
        src  = data_02142394->tbl[data_02142394->order[k]];
        dst  = buf;
        *dst = cnt = *src;
        n          = cnt + 1;
        dst++;
        src++;
        for (j = 0; j < n; j++) {
            a = 0xff;
            b = 0xff;
            c = 0xff;
            d = 0xff;
            e = 0xff;
            f = 0xff;
            func_020ab888(&src, &a, &b, &c, &d, &e, &f);
            while (a != 0xff) {
                if (a < 0x20) {
                    skip = 0;
                    if (e == 2 || e == 3) {
                        e = 0xff;
                        f = 0xff;
                        if (b == 0xff && c == 0xff && d == 0xff) {
                            skip = 1;
                        }
                    }
                    if (!skip) {
                        func_020ab5f8(&dst, a, b, c, d, e, f);
                    }
                }
                func_020ab888(&src, &a, &b, &c, &d, &e, &f);
            }
            *dst++ = 0;
            func_020ab5f8(&dst, 0x2a, 0xff, 0xff, 0xff, 0x1a, 0);
        }
        *dst++ = 0;
        func_020ab5f8(&dst, 0x2a, 0xff, 0xff, 0xff, 0x1a, 0);
        size            = (dst - buf + 3) & ~3;
        (*arg0)->pat[k] = func_02046808(size, 3, 4);
        func_02046254((*arg0)->pat[k], buf, size);
    }
    func_020467a4(buf);
}
