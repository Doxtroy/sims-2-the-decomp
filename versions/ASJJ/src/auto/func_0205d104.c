/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[0x1e];
    u8 used;
    u8 pad1f[0x24 - 0x1f];
} Entry;

typedef struct {
    u8 pad0[8];
    Entry entries[10];
} Board;

typedef struct {
    u8 pad0[0x26];
    u8 up;
    u8 down;
    u8 pad28[0x88 - 0x28];
    u8 state;
    s8 cursor;
    s8 top;
    u8 f8b;
    s8 count;
    u8 pad8d;
    u8 keyDown;
    u8 keyUp;
    u8 keyOk;
    u8 pad91[0x861 - 0x91];
    u8 redraw;
} Page;

extern s32 data_0211e4c8[];
extern u8 *data_0213df5c;

void func_02051b54(s32, s32, s32);
void func_02050984(s32, s32);
void func_02050acc(u8 *, s32);
s32 func_0205134c(s32, s32, s32, u8 *, s32);
u8 *func_020524a8(s32);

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

void func_0205d104(Page *o, s32 *y) {
    u8 i;
    u8 n;

    if (o->redraw != 0) {
        for (i = o->top; i < o->top + 4; i++) {
            if (o->top >= 4) {
                break;
            }
            if (i == o->cursor) {
                func_02051b54(6, 0, -1);
            } else {
                func_02051b54(5, 0, -1);
            }
            if (i != 0) {
                *y = func_0205134c(*y, 0x80, (i - o->top) * 0x14 + 0x2e, func_020524a8(data_0211e4c8[i]), 1);
            } else {
                if (CountUsed((Board *) (data_0213df5c + 0x3038)) < 10) {
                    func_02050984(CountUsed((Board *) (data_0213df5c + 0x3038)), 0);
                } else {
                    func_02050acc(func_020524a8(0x813), 0);
                }
                *y = func_0205134c(*y, 0x80, (i - o->top) * 0x14 + 0x2e, func_020524a8(data_0211e4c8[i]), 1);
            }
        }
        if (o->cursor == 0) {
            o->up   = 0;
            o->down = 1;
        } else if (o->cursor < 3) {
            o->up   = 1;
            o->down = 1;
        } else {
            o->up   = 1;
            o->down = 0;
        }
    }
    n = CountUsed((Board *) (data_0213df5c + 0x3038));
    if (n != o->count) {
        o->count  = n;
        o->redraw = 1;
    }
    if (o->keyDown != 0) {
        o->cursor++;
        if (o->cursor >= 4) {
            o->cursor = 3;
        }
        if (o->cursor > o->top + 3) {
            o->top++;
        }
        return;
    }
    if (o->keyUp != 0) {
        o->cursor--;
        if (o->cursor >= 4 || o->cursor < 0) {
            o->cursor = 0;
        }
        if (o->cursor < o->top) {
            o->top--;
        }
        return;
    }
    if (o->keyOk == 0) {
        return;
    }
    switch (o->cursor) {
        case 0:
            o->state = 2;
            break;
        case 1:
            o->state = 5;
            break;
        case 2:
            o->state = 4;
            break;
        case 3:
            o->state = 10;
            break;
    }
}
