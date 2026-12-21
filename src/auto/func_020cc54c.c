/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e434;
extern u8 *data_02139fa4;
extern u8 *data_0213d95c;
typedef struct {
    u16 x, y, w, h;
} Rect;
extern Rect data_02127b30[];
extern s32 data_0213d868;
extern u8 data_0213d7b0[];

void func_02048108(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_020c9ec0(void);
void func_020d59bc(s32 a);
s32 func_0204e230(s32 a, s32 b, s32 c, s32 d);
void func_02046384(s32 a, s32 b, s32 c);
void func_0204e688(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0205871c(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);

typedef struct {
    u32 pad;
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

void func_020cc54c(u8 *o) {
    s32 sel;
    s32 i;
    u8 *q;
    u16 x;
    u16 y;
    u8 *p;
    s32 n;
    s32 ok;

    if (*(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x228) == 5) {
        func_02048108(data_02139fa4, 0x18, 0, 0, 0, 0);
        func_02048108(data_02139fa4, 0, 1, 0, 0, 0);
        func_020c9ec0();
        return;
    }
    sel = -1;
    q   = data_0213d95c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    x = *(u16 *) (q + 0x2a);
    y = *(u16 *) (q + 0x2c);
    for (i = 0; i < 7; i++) {
        if (hit(x, y, &data_02127b30[i])) {
            sel = (s8) (u8) i;
            func_020d59bc(0x159);
            break;
        }
    }
    if (sel == 6) {
        selTab(o, sel);
        func_02048108(data_02139fa4, 0x2b, 0, 5, *(s32 *) (o + 0xc4), *(s32 *) (o + 0xc0));
        return;
    }
    if (sel != -1 && func_0204e230(data_0213d868, 1, *(s32 *) (data_0213d7b0 + 0xa4), sel) != 0) {
        selTab(o, sel);
        func_02046384(*(s32 *) (o + 0xc8), 0, 0x4400);
        n = *(s32 *) (o + 0xc0);
        if (func_0204e230(data_0213d868, 1, *(s32 *) (data_0213d7b0 + 0xa4), n) != 0) {
            func_0204e688(data_0213d868, 1, *(s32 *) (data_0213d7b0 + 0xa4), n, *(s32 *) (o + 0xc8), 0);
            ok = 1;
        } else {
            ok = 0;
        }
        if (ok == 0) {
            return;
        }
        func_02048108(data_02139fa4, 0x2b, 0, 5, *(s32 *) (o + 0xc8), *(s32 *) (o + 0xc0));
        return;
    }
    if (sel != -1) {
        selTab(o, sel);
        func_02048108(data_02139fa4, 0x2b, 0, 6, 0, 0);
        return;
    }
    if (*(s32 *) (o + 0xc0) == -1) {
        return;
    }
    if (hit(x, y, &data_02127b30[7])) {
        func_020d59bc(0x159);
        *(u32 *) (*(u8 **) (o + 0x98) + 4) &= ~1;
        *(u32 *) (*(u8 **) (o + 0x9c) + 4) |= 1;
        if (*(s32 *) (o + 0xc0) < 6) {
            o[0xbc] = 0;
            o[0xcc] = 0;
            p       = o;
            if (p != 0) {
                p += 0x24;
            }
            *(u8 **) (data_02139fa4 + 0x28) = p;
            func_0205871c(data_02139fa4, 0x97b, 0x97a, 3, 1, 1);
        } else {
            *(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x428) = 5;
        }
    }
}
