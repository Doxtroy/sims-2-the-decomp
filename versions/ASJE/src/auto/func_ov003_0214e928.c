/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *data;
    u16 count;
} Ent;

typedef struct {
    Ent a[2]; /* 6-byte items, modes 0 and 1 */
    Ent b[1]; /* 12-byte items, modes 2 and up */
} Tbl;

typedef struct {
    u8 first;
    u8 item;
} Sel;

typedef struct {
    Sel sel[6];
} Page;

typedef struct {
    u8 pad0[0x28];
    Page page[4];
    u8 pad58[0x76 - 0x58];
    u16 cur;
} State;

typedef struct {
    void *vt;
    State *st;
    u32 f8;
    u32 fc;
    Tbl *tbl;
    u16 mode;
} Obj;

void func_ov003_0214e3ac(Obj *o, u8 *item);
void func_ov003_0214dfc0(Obj *o, u8 *item);

void func_ov003_0214e928(Obj *o, s32 n) {
    u16 mode = o->mode;

    if (mode <= 1) {
        if (n >= o->tbl->a[mode].count) {
            return;
        }
        func_ov003_0214e3ac(o, o->tbl->a[mode].data + n * 6);
        {
            State *st = o->st;
            u32 cur   = st->cur;
            u32 other = o->mode ^ 1;

            /* Emits no code, but the register allocation needs it: probably a range check compiled out of the release build.
             */
            if (o->tbl->a[other].count != 0 && st->page[cur].sel[other].item >= o->tbl->a[other].count) {
            }
            func_ov003_0214e3ac(o, o->tbl->a[other].data + st->page[cur].sel[other].item * 6);
        }
    } else {
        if (n >= o->tbl->b[mode - 2].count) {
            return;
        }
        func_ov003_0214dfc0(o, o->tbl->b[mode - 2].data + n * 12);
    }
}
