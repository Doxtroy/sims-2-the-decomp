/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213df5c;
extern u8 *data_02139a84;
extern u8 *data_0213d43c;
typedef struct {
    u16 x, y, w, h;
} Rect;
extern Rect data_02127624[];
extern s32 data_0213d348;
extern u8 data_0213d290[];

void func_0204811c(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_0204e1cc(s32 a, s32 b, s32 c, s32 d);
void func_02046398(s32 a, s32 b, s32 c);
void func_0204e624(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_020d54a8(s32 a);

typedef struct {
    u32 unk_00;
    u8 *a;
    u8 *b;
} Tab;

static inline s32 hit(u16 x, u16 y, Rect *r) {
    u16 rh = r->h;
    u16 rw = r->w;
    u16 ry = r->y;
    u16 rx = r->x;
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

static inline void tabOff(Tab *t) {
    if (t->b != 0 && t->a != 0) {
        *(u32 *) (t->b + 4) &= ~1;
        *(u32 *) (t->a + 4) |= 1;
    }
}

static inline void tabOn(Tab *t) {
    if (t->b != 0 && t->a != 0) {
        *(u32 *) (t->a + 4) &= ~1;
        *(u32 *) (t->b + 4) |= 1;
    }
}

static inline void selTab(u8 *o, s32 n) {
    if (*(s32 *) (o + 0xc0) >= 0) {
        tabOff((Tab *) (o + 0x40) + *(s32 *) (o + 0xc0));
    }
    *(s32 *) (o + 0xc0) = n;
    tabOn((Tab *) (o + 0x40) + *(s32 *) (o + 0xc0));
}

void func_020ccc54(u8 *o) {
    s32 sel;
    s32 i;
    s32 ok;
    s32 cur;
    u8 *q;
    u16 x;
    u16 y;

    if (*(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x228) == 9) {
        func_0204811c(data_02139a84, 0x2e, 0, 0, 0, 0);
        func_0204811c(data_02139a84, 0x30, 1, 3, *(s32 *) (o + 0xc0), 0);
        return;
    }
    sel = -1;
    q   = data_0213d43c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    x = *(u16 *) (q + 0x2a);
    y = *(u16 *) (q + 0x2c);
    for (i = 0; i < 6; i++) {
        if (hit(x, y, &data_02127624[i])) {
            sel = (s8) (u8) i;
            break;
        }
    }
    if (sel != -1 && func_0204e1cc(data_0213d348, 1, *(s32 *) (data_0213d290 + 0xa4), sel) != 0) {
        selTab(o, sel);
        func_02046398(*(s32 *) (o + 0xc4), 0, 0x4400);
        cur = *(s32 *) (o + 0xc0);
        ok  = func_0204e1cc(data_0213d348, 1, *(s32 *) (data_0213d290 + 0xa4), cur)
                  ? (func_0204e624(data_0213d348, 1, *(s32 *) (data_0213d290 + 0xa4), cur, *(s32 *) (o + 0xc4), 0), 1)
                  : 0;
        if (ok != 0) {
            func_020d54a8(0x159);
            func_0204811c(data_02139a84, 0x2b, 0, 5, *(s32 *) (o + 0xc4), *(s32 *) (o + 0xc0));
            return;
        }
        func_0204811c(data_02139a84, 0x2b, 0, 6, 0, 0);
        return;
    }
    if (*(s32 *) (o + 0xc0) == -1) {
        return;
    }
    if (hit(x, y, &data_02127624[6])) {
        func_020d54a8(0x159);
        tabOn((Tab *) (o + 0x40) + 6);
        *(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x428) = 9;
    }
}
