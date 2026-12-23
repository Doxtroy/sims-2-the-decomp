/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[0x1c];
    u16 id;
    u8 used;
    u8 named;
    u8 pad20[0x24 - 0x20];
} Entry;

typedef struct {
    u8 pad0[8];
    Entry entries[10];
} Board;

typedef struct {
    u8 pad0[0x26];
    u8 up;
    u8 down;
    u8 pad28[0x56 - 0x28];
    s8 picked;
    u8 pad57[0x88 - 0x57];
    u8 state;
    s8 cursor;
    s8 top;
    u8 f8b;
    s8 f8c;
    s8 count;
    u8 keyDown;
    u8 keyUp;
    u8 keyOk;
    u8 pad91[0x861 - 0x91];
    u8 redraw;
} Page;

extern u8 *data_0213e434;
extern u8 data_02131f1c[];

void func_02051a50(s32, s32, s32);
void func_0204d168(void *, u8 *, s32);
void func_020509e8(s32, s32);
s32 func_02051338(s32, s32, s32, u8 *, s32);
u8 *func_02052258(s32);
u8 *func_0210a69c(u8 *, u8 *);
s32 func_0210a774(u8 *);
int func_0210823c(u8 *, u8 *, ...);

static inline u8 CountUsed(Board *b) {
    u8 n = 0;
    u8 i;

    for (i = 0; i < 10; i++) {
        if (b->entries[i].used != 0) {
            n++;
        }
    }
    return n;
}

static inline void Header(Page *o, s32 *y, u8 *buf) {
    u8 *d;
    s32 t;

    if (o->redraw != 0) {
        func_02051a50(5, 0, -1);
        func_0204d168(data_0213e434 + 0x47f0, buf, 0x1e);
        *y = func_02051338(*y, 0xb2, 0x16, buf, 1);
        d  = data_0213e434 + 0x47f0;
        t  = *(s32 *) (d + 4);
        func_020509e8(*(s32 *) (d + 8), 0);
        func_020509e8(t, 1);
        *y = func_02051338(*y, 0x70, 0x16, func_02052258(0x83c), 1);
    }
    if ((u8) * (s32 *) (data_0213e434 + 0x4804) != o->f8b) {
        o->f8b    = *(s32 *) (data_0213e434 + 0x4804);
        o->redraw = 1;
    }
}

void func_0205bda0(Page *o, s32 *y, u8 *buf) {
    u8 i;
    s32 len;
    Board *b;

    if (o->redraw != 0) {
        for (i = o->top; i < o->top + 4; i++) {
            b = (Board *) (data_0213e434 + 0x3030);
            if (o->top >= CountUsed(b) + 1) {
                break;
            }
            if (i == o->cursor) {
                func_02051a50(6, 0, -1);
            } else {
                func_02051a50(5, 0, -1);
            }
            b = (Board *) (data_0213e434 + 0x3030);
            if (i < CountUsed(b)) {
                buf[0] = 0;
                if (((Board *) (data_0213e434 + 0x3030))->entries[i].named == 0) {
                    func_0210a69c(buf, func_02052258(0xa1b));
                }
                len = func_0210a774(buf);
                func_0210a69c(buf + len, func_02052258(((Board *) (data_0213e434 + 0x3030))->entries[i].id + 0x143));
                *y = func_02051338(*y, 0x80, (i - o->top) * 0x14 + 0x2e, buf, 1);
            } else if (i == CountUsed(b)) {
                func_0210823c(buf, data_02131f1c, func_02052258(0x816));
                *y = func_02051338(*y, 0x80, (i - o->top) * 0x14 + 0x2e, buf, 1);
            }
        }
        b = (Board *) (data_0213e434 + 0x3030);
        if (CountUsed(b) != 0) {
            if (o->cursor == 0) {
                o->down = 1;
                o->up   = 0;
            } else if (o->cursor < CountUsed(b) - 1) {
                o->down = 1;
                o->up   = 1;
            } else {
                o->down = 0;
                o->up   = 1;
            }
        } else {
            o->down = 0;
            o->up   = 0;
        }
    }
    if (o->redraw != 0) {
        Header(o, y, buf);
    }
    if (o->keyDown != 0) {
        o->cursor++;
        b = (Board *) (data_0213e434 + 0x3030);
        if (o->cursor >= CountUsed(b) + 1) {
            o->cursor = CountUsed(b);
        }
        if (o->cursor > o->top + 3) {
            o->top++;
        }
    } else if (o->keyUp != 0) {
        o->cursor--;
        if (o->cursor >= CountUsed((Board *) (data_0213e434 + 0x3030)) + 1 || o->cursor < 0) {
            o->cursor = 0;
        }
        if (o->cursor < o->top) {
            o->top--;
        }
    } else if (o->keyOk != 0) {
        if (o->cursor < CountUsed((Board *) (data_0213e434 + 0x3030))) {
            o->state  = 3;
            o->picked = o->cursor;
        } else {
            o->state = 0;
        }
    }
    b = (Board *) (data_0213e434 + 0x3030);
    if (o->count != CountUsed(b)) {
        o->count  = CountUsed(b);
        o->redraw = 1;
    }
}
