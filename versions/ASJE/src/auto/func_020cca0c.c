/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e2f4;
extern u8 *data_02139e64;
extern u8 *data_0213d81c;
typedef struct {
    u16 x, y, w, h;
} Rect;
extern Rect data_02127934[];
extern s32 data_0213d728;
extern u8 data_0213d670[];

void func_02048090(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_020c9df8(void);
void func_020a7fa0(s32 a, s32 b);
s32 func_0204e1b8(s32 a, s32 b, s32 c, s32 d);
void func_020d4f50(void);
void func_020586a4(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);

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

void func_020cca0c(u8 *o) {
    s32 kind;
    s32 sel;
    s32 i;
    u8 *q;
    u16 x;
    u16 y;
    u8 *p;

    kind = *(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x228);
    if (kind == 5) {
        func_02048090(data_02139e64, 0x18, 0, 0, 0, 0);
        func_02048090(data_02139e64, 0, 1, 0, 0, 0);
        func_020c9df8();
        return;
    }
    if (kind == 10) {
        func_02048090(data_02139e64, 0x2e, 0, 0, 0, 0);
        func_02048090(data_02139e64, 0x30, 1, 4, *(s32 *) (o + 0xc0), 0);
        return;
    }
    sel = -1;
    q   = data_0213d81c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    x = *(u16 *) (q + 0x2a);
    y = *(u16 *) (q + 0x2c);
    for (i = 0; i < 4; i++) {
        if (hit(x, y, &data_02127934[i])) {
            sel = (s8) (u8) i;
            break;
        }
    }
    if (sel == 3) {
        selTab(o, sel);
        func_020a7fa0(0, *(s32 *) (o + 0xc4));
        return;
    }
    if (sel != -1 && func_0204e1b8(data_0213d728, 2, *(s32 *) (data_0213d670 + 0xa4), sel) != 0) {
        selTab(o, sel);
        func_020a7fa0(*(s32 *) (o + 0xc0), 0);
        return;
    }
    if (sel != -1) {
        func_020d4f50();
        selTab(o, sel);
        return;
    }
    if (*(s32 *) (o + 0xc0) == -1) {
        return;
    }
    if (hit(x, y, &data_02127934[4])) {
        tabOn((Tab *) (o + 0x40) + 3);
        if (*(s32 *) (o + 0xc0) < 3) {
            o[0xbc] = 1;
            o[0xbd] = 1;
            o[0xcc] = 0;
            p       = o;
            if (p != 0) {
                p += 0x24;
            }
            *(u8 **) (data_02139e64 + 0x28) = p;
            func_020586a4(data_02139e64, 0x97b, 0x97a, 3, 1, 1);
        } else {
            *(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x428) = 5;
        }
    }
}
