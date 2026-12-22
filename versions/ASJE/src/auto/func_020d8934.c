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

extern G848 data_02142708;
extern GE48 data_02142d08;
extern u8 *data_02142394;
extern GD8 data_02142398;
extern u8 data_02142c98[];
extern u8 data_02142cc4[];
extern u8 data_02142cf4[];

void func_020d3b7c(s32 i);
void func_01ff8330(s32 n);
void func_020d6dec(s16 *buf, s32 n);
void func_020d79c0(void *a, void *b, s32 n);
void func_020fad58(void *p, u32 size);
void lbl_020fd2d4(u16 a, u8 b, u8 c, s32 d);

void func_020d8934(void) {
    u8 *saved;
    s32 m;
    u32 np;
    s32 i;
    s16 *buf;
    s32 n;

    if (data_02142708.flags & 8) {
        n                  = data_02142d08.tick;
        data_02142d08.tick = 0;
    } else {
        s32 d;
        u16 t;
        if (data_02142708.flags & 4) {
            return;
        }
        t = *(vu16 *) 0x0400010C;
        d = t - data_02142d08.tick;
        if (d < 0) {
            d += 0x10000;
        }
        n                  = (d << 2) & 0x7FF;
        data_02142d08.tick = t;
    }
    saved = data_02142394;
    while (n > 0) {
        m = n;
        for (i = 0; i < 3; i++) {
            if (data_02142398.v[i] != NULL && data_02142398.v[i]->state == 1) {
                if (data_02142398.v[i]->pos <= 0x40000) {
                    func_020d3b7c(i);
                    data_02142398.v[i]->pos += data_02142398.v[i]->step;
                }
                if ((data_02142398.v[i]->pos >> 16) < m) {
                    m = (data_02142398.v[i]->pos >> 16) & ~3;
                }
            }
        }
        np = data_02142708.pos + m;
        if (np >= 0x800) {
            m  = 0x800 - data_02142708.pos;
            np = 0;
        }
        if (m > 0) {
            buf = data_02142708.buf + data_02142708.pos;
            func_01ff8330(m);
            if (data_02142708.f65c != 0) {
                func_020d6dec(buf, (u32) m >= 32 ? 32 : m);
            }
            if (data_02142708.f590 != 7) {
                func_020d79c0(data_02142c98, data_02142cc4, m);
                func_020d79c0(data_02142c98, data_02142cf4, m);
            }
            n -= m;
            for (i = 0; i < 3; i++) {
                Voice *v = data_02142398.v[i];
                if (v != NULL && v->state == 1) {
                    v->pos -= m << 16;
                }
            }
        }
        data_02142708.pos = np;
    }
    func_020fad58(data_02142708.buf, 0x2000);
    data_02142394 = saved;
    if (data_02142708.flags & 8) {
        data_02142708.flags &= ~0xC;
        lbl_020fd2d4(data_02142d08.f58, data_02142708.f65a, data_02142708.f65b, 0);
    }
}
