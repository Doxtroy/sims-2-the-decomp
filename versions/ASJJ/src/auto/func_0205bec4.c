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

extern u8 *data_0213df5c;
extern u8 data_02131a0c[];

void func_02051b54(s32, s32, s32);
void func_0204d104(void *, u8 *, s32);
void func_02050984(s32, s32);
s32 func_0205134c(s32, s32, s32, u8 *, s32);
u8 *func_020524a8(s32);
u8 *func_0210a188(u8 *, u8 *);
s32 func_0210a260(u8 *);
int func_02107d28(u8 *, u8 *, ...);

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
        func_02051b54(5, 0, -1);
        func_0204d104(data_0213df5c + 0x47f8, buf, 0x1e);
        *y = func_0205134c(*y, 0xb2, 0x16, buf, 1);
        d  = data_0213df5c + 0x47f8;
        t  = *(s32 *) (d + 4);
        func_02050984(*(s32 *) (d + 8), 0);
        func_02050984(t, 1);
        *y = func_0205134c(*y, 0x70, 0x16, func_020524a8(0x83c), 1);
    }
    if ((u8) * (s32 *) (data_0213df5c + 0x480c) != o->f8b) {
        o->f8b    = *(s32 *) (data_0213df5c + 0x480c);
        o->redraw = 1;
    }
}

void func_0205bec4(Page *o, s32 *y, u8 *buf) {
    u8 i;
    s32 len;
    Board *b;

    if (o->redraw != 0) {
        for (i = o->top; i < o->top + 4; i++) {
            b = (Board *) (data_0213df5c + 0x3038);
            if (o->top >= CountUsed(b) + 1) {
                break;
            }
            if (i == o->cursor) {
                func_02051b54(6, 0, -1);
            } else {
                func_02051b54(5, 0, -1);
            }
            b = (Board *) (data_0213df5c + 0x3038);
            if (i < CountUsed(b)) {
                buf[0] = 0;
                if (((Board *) (data_0213df5c + 0x3038))->entries[i].named == 0) {
                    func_0210a188(buf, func_020524a8(0xa1b));
                }
                len = func_0210a260(buf);
                func_0210a188(buf + len, func_020524a8(((Board *) (data_0213df5c + 0x3038))->entries[i].id + 0x143));
                *y = func_0205134c(*y, 0x80, (i - o->top) * 0x14 + 0x2e, buf, 1);
            } else if (i == CountUsed(b)) {
                func_02107d28(buf, data_02131a0c, func_020524a8(0x816));
                *y = func_0205134c(*y, 0x80, (i - o->top) * 0x14 + 0x2e, buf, 1);
            }
        }
        b = (Board *) (data_0213df5c + 0x3038);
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
        b = (Board *) (data_0213df5c + 0x3038);
        if (o->cursor >= CountUsed(b) + 1) {
            o->cursor = CountUsed(b);
        }
        if (o->cursor > o->top + 3) {
            o->top++;
        }
    } else if (o->keyUp != 0) {
        o->cursor--;
        if (o->cursor >= CountUsed((Board *) (data_0213df5c + 0x3038)) + 1 || o->cursor < 0) {
            o->cursor = 0;
        }
        if (o->cursor < o->top) {
            o->top--;
        }
    } else if (o->keyOk != 0) {
        if (o->cursor < CountUsed((Board *) (data_0213df5c + 0x3038))) {
            o->state  = 3;
            o->picked = o->cursor;
        } else {
            o->state = 0;
        }
    }
    b = (Board *) (data_0213df5c + 0x3038);
    if (o->count != CountUsed(b)) {
        o->count  = CountUsed(b);
        o->redraw = 1;
    }
}
