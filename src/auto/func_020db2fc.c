/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Strm {
    u8 unk_00[0x6C];
    s32 unk_6C;
    u32 rate;
    s32 bits;
    s32 channels;
    u8 unk_7C[0x88 - 0x7C];
    s32 ch0;
    s32 ch1;
    s32 alarm;
    void *buf0;
    void *buf1;
    s32 size;
    u8 unk_A0[4];
    s32 unk_A4;
    u8 unk_A8[4];
    void *proc;
} Strm;

typedef enum {
    FMT8,
    FMT16
} Fmt;

void *func_020de8e4(s32 size);
void func_02108108(void *p, s32 v, s32 n);
void func_020fd1d4(s32 ch, Fmt fmt, void *data, s32 loop, s32 start, s32 len, s32 vol, s32 shift, s32 timer, s32 pan);
s32 func_020daf90(u32 rate, s32 a, s32 b);
void func_020fd310(s32 alarm, s32 tick, s32 period, void *cb, void *arg);
void func_020db4b8(void *);
void func_020db4d0(void *);
void func_020db66c(void *);

s32 func_020db2fc(Strm *s) {
    s32 timer;
    s32 rate;

    timer   = (0xFFB0FF + (s->rate >> 1)) / s->rate;
    rate    = 0xFFB0FF / timer;
    s->size = ((rate / 4) * s->bits / 8 + 3) & ~3;
    s->buf0 = func_020de8e4(s->size * s->channels);
    if (s->buf0 == 0) {
        return 0;
    }
    func_02108108(s->buf0, 0, s->size * s->channels);
    func_020fd1d4(s->ch0, s->bits == 8 ? FMT8 : FMT16, s->buf0, 1, 0, s->size >> 2, 0x7F, 0, timer,
                  s->channels == 1 ? 0x40 : 0);
    s->unk_6C = func_020daf90(s->rate, 0x10000, rate);
    if (s->channels == 2) {
        s->buf1 = (u8 *) s->buf0 + s->size;
        func_020fd1d4(s->ch1, s->bits == 8 ? FMT8 : FMT16, s->buf1, 1, 0, s->size >> 2, 0x7F, 0, timer, 0x7F);
    }
    s->unk_A4 = 1;
    s->proc   = s->channels == 2 ? (void *) func_020db4d0 : (void *) func_020db66c;
    func_020fd310(s->alarm, 0, 0x7FD8, func_020db4b8, s);
    return 1;
}
