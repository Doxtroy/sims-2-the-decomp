/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e2f4;
extern u8 *data_02139e64;
extern u8 *data_0213d81c;
typedef struct {
    u16 x, y, w, h;
} Rect;
extern Rect data_021279bc[];
extern s32 data_0213d728;
extern u8 data_0213d670[];

void func_02048090(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_0204e1b8(s32 a, s32 b, s32 c, s32 d);
void func_0204630c(s32 a, s32 b, s32 c);
void func_0204e610(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_020d5880(s32 a);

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

void func_020cd02c(u8 *o) {
    s32 sel;
    s32 i;
    s32 ok;
    s32 cur;
    u8 *q;
    u16 x;
    u16 y;

    if (*(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x228) == 9) {
        func_02048090(data_02139e64, 0x2e, 0, 0, 0, 0);
        func_02048090(data_02139e64, 0x30, 1, 3, *(s32 *) (o + 0xc0), 0);
        return;
    }
    sel = -1;
    q   = data_0213d81c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    x = *(u16 *) (q + 0x2a);
    y = *(u16 *) (q + 0x2c);
    for (i = 0; i < 6; i++) {
        if (hit(x, y, &data_021279bc[i])) {
            sel = (s8) (u8) i;
            break;
        }
    }
    if (sel != -1 && func_0204e1b8(data_0213d728, 1, *(s32 *) (data_0213d670 + 0xa4), sel) != 0) {
        selTab(o, sel);
        func_0204630c(*(s32 *) (o + 0xc4), 0, 0x4400);
        cur = *(s32 *) (o + 0xc0);
        ok  = func_0204e1b8(data_0213d728, 1, *(s32 *) (data_0213d670 + 0xa4), cur)
                  ? (func_0204e610(data_0213d728, 1, *(s32 *) (data_0213d670 + 0xa4), cur, *(s32 *) (o + 0xc4), 0), 1)
                  : 0;
        if (ok != 0) {
            func_020d5880(0x159);
            func_02048090(data_02139e64, 0x2b, 0, 5, *(s32 *) (o + 0xc4), *(s32 *) (o + 0xc0));
            return;
        }
        func_02048090(data_02139e64, 0x2b, 0, 6, 0, 0);
        return;
    }
    if (*(s32 *) (o + 0xc0) == -1) {
        return;
    }
    if (hit(x, y, &data_021279bc[6])) {
        func_020d5880(0x159);
        tabOn((Tab *) (o + 0x40) + 6);
        *(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x428) = 9;
    }
}
