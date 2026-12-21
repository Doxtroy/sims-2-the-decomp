/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef volatile u16 vu16;

typedef struct {
    s16 *buf;
    u32 pos;
    u8 pad8[4];
    volatile u32 flags;
    u8 pad10[0x590 - 0x10];
    u8 f590;
    u8 pad591[0x65A - 0x591];
    u8 f65a;
    u8 f65b;
    s32 f65c;
} G848;

typedef struct {
    u8 pad0[0x58];
    u16 f58;
    u8 pad5a[6];
    u16 tick;
} GE48;

typedef struct {
    u8 pad0[0x18];
    s32 step;
    s32 pos;
    u8 pad20[8];
    u8 state;
} Voice;

typedef struct {
    u8 pad0[8];
    Voice *v[3];
} GD8;

extern G848 data_02142848;
extern GE48 data_02142e48;
extern u8 *data_021424d4;
extern GD8 data_021424d8;
extern u8 data_02142dd8[];
extern u8 data_02142e04[];
extern u8 data_02142e34[];

void func_020d3cb8(s32 i);
void func_01ff8330(s32 n);
void func_020d6f28(s16 *buf, s32 n);
void func_020d7afc(void *a, void *b, s32 n);
void func_020fae94(void *p, u32 size);
void lbl_020fd410(u16 a, u8 b, u8 c, s32 d);

void func_020d8a70(void) {
    u8 *saved;
    s32 m;
    u32 np;
    s32 i;
    s16 *buf;
    s32 n;

    if (data_02142848.flags & 8) {
        n                  = data_02142e48.tick;
        data_02142e48.tick = 0;
    } else {
        s32 d;
        u16 t;
        if (data_02142848.flags & 4) {
            return;
        }
        t = *(vu16 *) 0x0400010C;
        d = t - data_02142e48.tick;
        if (d < 0) {
            d += 0x10000;
        }
        n                  = (d << 2) & 0x7FF;
        data_02142e48.tick = t;
    }
    saved = data_021424d4;
    while (n > 0) {
        m = n;
        for (i = 0; i < 3; i++) {
            if (data_021424d8.v[i] != NULL && data_021424d8.v[i]->state == 1) {
                if (data_021424d8.v[i]->pos <= 0x40000) {
                    func_020d3cb8(i);
                    data_021424d8.v[i]->pos += data_021424d8.v[i]->step;
                }
                if ((data_021424d8.v[i]->pos >> 16) < m) {
                    m = (data_021424d8.v[i]->pos >> 16) & ~3;
                }
            }
        }
        np = data_02142848.pos + m;
        if (np >= 0x800) {
            m  = 0x800 - data_02142848.pos;
            np = 0;
        }
        if (m > 0) {
            buf = data_02142848.buf + data_02142848.pos;
            func_01ff8330(m);
            if (data_02142848.f65c != 0) {
                func_020d6f28(buf, (u32) m >= 32 ? 32 : m);
            }
            if (data_02142848.f590 != 7) {
                func_020d7afc(data_02142dd8, data_02142e04, m);
                func_020d7afc(data_02142dd8, data_02142e34, m);
            }
            n -= m;
            for (i = 0; i < 3; i++) {
                Voice *v = data_021424d8.v[i];
                if (v != NULL && v->state == 1) {
                    v->pos -= m << 16;
                }
            }
        }
        data_02142848.pos = np;
    }
    func_020fae94(data_02142848.buf, 0x2000);
    data_021424d4 = saved;
    if (data_02142848.flags & 8) {
        data_02142848.flags &= ~0xC;
        lbl_020fd410(data_02142e48.f58, data_02142848.f65a, data_02142848.f65b, 0);
    }
}
