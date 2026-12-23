/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Elem {
    u8 pad[0x54];
    s32 count;
} Elem;

typedef struct Mgr {
    Elem elems[1];
} Mgr;

typedef struct Tbl {
    u8 pad[4];
} Tbl;

typedef struct Game {
    u8 pad0[0x21e4];
    Tbl tbl;
    u8 pad1[0x41f8 - 0x21e0];
    Mgr mgr;
} Game;

typedef struct Ctx {
    u8 pad[0xf4];
    s32 id;
} Ctx;

extern Game *data_0213df5c;
extern Ctx *data_0213e0a8;

s32 *func_02077d80(Tbl *, s32);
s32 func_02073f74(s32);
s32 func_0204cbc0(s32, s32);
s32 func_020739bc(Mgr *, s32, s32);

void func_02062ce4(s32 id) {
    s32 idx;
    s32 cur;
    s32 n;
    Elem *e;

    idx = func_02073f74(*func_02077d80(&data_0213df5c->tbl, id));
    e   = &data_0213df5c->mgr.elems[idx];
    cur = data_0213e0a8->id;
    n   = 5;

    if (cur == *func_02077d80(&data_0213df5c->tbl, id)) {
        return;
    }
    if (e->count == 0) {
        return;
    }
    while (n--) {
        if (func_020739bc(&data_0213df5c->mgr, idx, func_0204cbc0(0, e->count - 1))) {
            return;
        }
    }
}
