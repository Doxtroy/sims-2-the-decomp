/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 f0;
    s32 s[4];
    u8 c[4];
    s32 f18;
    u16 f1c;
    u8 flag;
    u8 f1f;
    s32 f20;
} Elem;

typedef struct {
    u8 pad[8];
    Elem e[10];
} List;

typedef struct {
    u8 pad0[0x53];
    u8 name[0x3030 - 0x53];
    List list;
} Game;

typedef struct {
    u8 pad0[0x26];
    u8 up;
    u8 down;
    u8 pad28[0x56 - 0x28];
    s8 cur;
    s8 last;
    u8 pad58[0x88 - 0x58];
    u8 state;
    s8 cursor;
    s8 top;
    u8 f8b;
    u8 pad8c[2];
    u8 keyDown;
    u8 keyUp;
    u8 keyOk;
    u8 pad91[0x861 - 0x91];
    u8 redraw;
} Page;

extern Game *data_0213e434;
extern u8 data_0213e428;
extern char data_02131f1c[];

void func_020d59bc(s32);
void func_02051a50(s32, s32, s32);
u8 *func_02052258(s32);
int func_0210823c(u8 *, const char *, ...);
s32 func_02051338(s32, s32, s32, u8 *, s32);
void func_02050af0(u8 *, s32);
void func_020509e8(s32, s32);
s32 func_02051980(u8 *, u8 *);
u8 *func_02051770(u8 *, s32);
s32 func_02051424(s32, s32, s32, s32, u8 **, s32, s32 *);
void func_0204d168(void *, u8 *, s32);
void func_0205e9ac(List *, u8);

static inline void Header(Page *o, s32 *y, u8 *buf) {
    u8 *d;
    s32 t;

    if (o->redraw != 0) {
        func_02051a50(5, 0, -1);
        func_0204d168((u8 *) data_0213e434 + 0x47f0, buf, 0x1e);
        *y = func_02051338(*y, 0xb2, 0x16, buf, 1);
        d  = (u8 *) data_0213e434 + 0x47f0;
        t  = *(s32 *) (d + 4);
        func_020509e8(*(s32 *) (d + 8), 0);
        func_020509e8(t, 1);
        *y = func_02051338(*y, 0x70, 0x16, func_02052258(0x83c), 1);
    }
    if ((u8) * (s32 *) ((u8 *) data_0213e434 + 0x4804) != o->f8b) {
        o->f8b    = *(s32 *) ((u8 *) data_0213e434 + 0x4804);
        o->redraw = 1;
    }
}

static inline u8 CountUsed(List *b) {
    u8 n = 0;
    u8 i;

    for (i = 0; i < 10; i++) {
        if (b->e[i].flag != 0) {
            n++;
        }
    }
    return n;
}

void func_0205c414(Page *o, s32 *y, u8 *buf) {
    s32 lim;
    u8 *r;
    u8 *p;
    u8 n;
    u8 i;
    Elem *e;

    if (o->redraw != 0) {
        data_0213e434->list.e[(u8) o->cur].f1f = 1;
        if (o->last != o->cur) {
            func_020d59bc(data_0213e434->list.e[(u8) o->cur].f20);
            o->last = o->cur;
        }
        func_02051a50(5, 0, -1);
        if (0 - o->top >= 0 && 0 - o->top <= 3) {
            if (o->cursor == 0) {
                func_02051a50(6, 0, -1);
            } else {
                func_02051a50(5, 0, -1);
            }
            func_0210823c(buf, data_02131f1c, func_02052258(data_0213e434->list.e[(u8) o->cur].f1c + 0x143));
            *y = func_02051338(*y, 0x80, (0 - o->top) * 0x14 + 0x2e, buf, 1);
        }
        lim = 0x7fffffff;
        e   = &data_0213e434->list.e[(u8) o->cur];
        for (i = 0; i < 4; i++) {
            if (i == 0 && e->s[i] == 0) {
                func_02050af0(data_0213e434->name, 0);
            } else if (e->c[i] != 0 || e->s[i] == 0) {
                func_020509e8(e->s[i], i);
            } else {
                func_02050af0(func_02052258(e->s[i]), i);
            }
        }
        func_02051980(func_02052258(data_0213e434->list.e[(u8) o->cur].f18), buf);
        r = buf;
        n = 1;
        while (r != 0 && *r != 0) {
            r = func_02051770(r, 0xaa);
            n++;
        }
        p = buf;
        n = 1;
        while (p != 0 && *p != 0) {
            if (o->top - n <= 0 && n - o->top < 4) {
                u8 *q;
                if (o->cursor == n) {
                    func_02051a50(6, 0, -1);
                } else {
                    func_02051a50(5, 0, -1);
                }
                q  = p;
                *y = func_02051424(*y, 0x80, (n - o->top) * 0x14 + 0x2e, 0xaa, &q, 1, &lim);
                p  = q;
            } else {
                p = func_02051770(p, 0xaa);
            }
            n++;
        }
        data_0213e428 = n;
        if (o->cursor == n) {
            func_02051a50(6, 0, -1);
        } else {
            func_02051a50(5, 0, -1);
        }
        if (n - o->top >= 0 && n - o->top <= 3) {
            func_0210823c(buf, data_02131f1c, func_02052258(0x81a));
            *y = func_02051338(*y, 0x80, (n - o->top) * 0x14 + 0x2e, buf, 1);
        }
        if (o->cursor == n + 1) {
            func_02051a50(6, 0, -1);
        } else {
            func_02051a50(5, 0, -1);
        }
        if (n + 1 - o->top >= 0 && n + 1 - o->top <= 3) {
            func_0210823c(buf, data_02131f1c, func_02052258(0x819));
            *y = func_02051338(*y, 0x80, (n + 1 - o->top) * 0x14 + 0x2e, buf, 1);
        }
        if (o->cursor == n + 2) {
            func_02051a50(6, 0, -1);
        } else {
            func_02051a50(5, 0, -1);
        }
        if (n + 2 - o->top >= 0 && n + 2 - o->top <= 3) {
            func_0210823c(buf, data_02131f1c, func_02052258(0x816));
            *y = func_02051338(*y, 0x80, (n + 2 - o->top) * 0x14 + 0x2e, buf, 1);
        }
        if (o->cursor == 0) {
            o->down = 1;
            o->up   = 0;
        } else if (o->cursor < n + 2) {
            o->down = 1;
            o->up   = 1;
        } else {
            o->down = 0;
            o->up   = 1;
        }
    }
    if (o->redraw != 0) {
        Header(o, y, buf);
    }
    if (o->keyDown != 0) {
        o->cursor++;
        if (o->cursor >= data_0213e428 + 3) {
            o->cursor = data_0213e428 + 2;
        }
        if (o->cursor > o->top + 1) {
            o->top++;
        }
        return;
    }
    if (o->keyUp != 0) {
        o->cursor--;
        if (o->cursor >= data_0213e428 + 3 || o->cursor < 0) {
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
    if (o->cursor == data_0213e428) {
        o->cursor = 0;
        o->top    = 0;
        if (CountUsed(&data_0213e434->list) != 0) {
            o->cur++;
            while (data_0213e434->list.e[(u8) o->cur].flag == 0) {
                o->cur++;
                if (o->cur >= 10) {
                    o->cur = 0;
                }
            }
            return;
        }
        o->state = 2;
        return;
    }
    if (o->cursor == data_0213e428 + 1) {
        o->last = -1;
        func_0205e9ac(&data_0213e434->list, o->cur);
        o->cur = 0;
        e      = &data_0213e434->list.e[(u8) o->cur];
        if (e->flag == 0 || e->f18 == 0) {
            o->state = 2;
        }
        o->cursor = 0;
        o->top    = 0;
        return;
    }
    if (o->cursor == data_0213e428 + 2) {
        o->last  = -1;
        o->state = 2;
    }
}
