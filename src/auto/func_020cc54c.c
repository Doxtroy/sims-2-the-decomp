/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x;
    u32 flags;
} Obj;
typedef struct {
    s32 x;
    Obj *a;
    Obj *b;
} It;
typedef struct {
    u16 x, y, w, h;
} Rect;

extern u8 *data_0213e434;
extern u8 *data_02139fa4;
extern u8 *data_0213d95c;
extern Rect data_02127b30[];
extern u8 *data_0213d868;
extern u8 data_0213d7b0[];

void func_02048108(void *, s32, s32, s32, s32, s32);
void func_020c9ec0(void);
void func_020d59bc(s32);
s32 func_0204e230(void *, s32, s32, s32);
void func_02046384(s32, s32, s32);
void func_0204e688(void *, s32, s32, s32, s32, s32);
void func_0205871c(void *, s32, s32, s32, s32, s32);

void func_020cc54c(u8 *a) {
    s32 r6;
    u16 px;
    u16 py;
    u8 *p;
    s32 i;
    s32 ok;
    s32 sel;
    u16 y;
    u16 w;
    u16 h;
    u16 x;
    s32 hit;
    It *it;

    if (*(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x228) == 5) {
        func_02048108(data_02139fa4, 0x18, 0, 0, 0, 0);
        func_02048108(data_02139fa4, 0, 1, 0, 0, 0);
        func_020c9ec0();
        return;
    }
    r6 = -1;
    p  = data_0213d95c;
    if ((((u32) p[0] << 27) >> 31) == 0) {
        return;
    }
    px = *(u16 *) (p + 0x2a);
    py = *(u16 *) (p + 0x2c);
    for (i = 0; i < 7; i++) {
        h = data_02127b30[i].h;
        w = data_02127b30[i].w;
        y = data_02127b30[i].y;
        x = data_02127b30[i].x;
        if (px >= x && px < x + w && py >= y && py < y + h) {
            hit = 1;
        } else {
            hit = 0;
        }
        if (hit != 0) {
            r6 = (s8) (u8) i;
            func_020d59bc(0x159);
            break;
        }
    }
    if (r6 == 6) {
        sel = *(s32 *) (a + 0xc0);
        if (sel >= 0) {
            it = (It *) (a + 0x40) + sel;
            if (it->b != 0 && it->a != 0) {
                it->b->flags &= ~1;
                it->a->flags |= 1;
            }
        }
        *(s32 *) (a + 0xc0) = r6;
        it                  = (It *) (a + 0x40) + *(s32 *) (a + 0xc0);
        if (it->b != 0 && it->a != 0) {
            it->a->flags &= ~1;
            it->b->flags |= 1;
        }
        func_02048108(data_02139fa4, 0x2b, 0, 5, *(s32 *) (a + 0xc4), *(s32 *) (a + 0xc0));
        return;
    }
    if (r6 != -1) {
        if (func_0204e230(data_0213d868, 1, *(s32 *) (data_0213d7b0 + 0xa4), r6) != 0) {
            sel = *(s32 *) (a + 0xc0);
            if (sel >= 0) {
                it = (It *) (a + 0x40) + sel;
                if (it->b != 0 && it->a != 0) {
                    it->b->flags &= ~1;
                    it->a->flags |= 1;
                }
            }
            *(s32 *) (a + 0xc0) = r6;
            it                  = (It *) (a + 0x40) + *(s32 *) (a + 0xc0);
            if (it->b != 0 && it->a != 0) {
                it->a->flags &= ~1;
                it->b->flags |= 1;
            }
            func_02046384(*(s32 *) (a + 0xc8), 0, 0x4400);
            sel = *(s32 *) (a + 0xc0);
            ok  = func_0204e230(data_0213d868, 1, *(s32 *) (data_0213d7b0 + 0xa4), sel)
                      ? (func_0204e688(data_0213d868, 1, *(s32 *) (data_0213d7b0 + 0xa4), sel, *(s32 *) (a + 0xc8), 0), 1)
                      : 0;
            if (ok == 0) {
                return;
            }
            func_02048108(data_02139fa4, 0x2b, 0, 5, *(s32 *) (a + 0xc8), *(s32 *) (a + 0xc0));
            return;
        }
    }
    if (r6 != -1) {
        sel = *(s32 *) (a + 0xc0);
        if (sel >= 0) {
            it = (It *) (a + 0x40) + sel;
            if (it->b != 0 && it->a != 0) {
                it->b->flags &= ~1;
                it->a->flags |= 1;
            }
        }
        *(s32 *) (a + 0xc0) = r6;
        it                  = (It *) (a + 0x40) + *(s32 *) (a + 0xc0);
        if (it->b != 0 && it->a != 0) {
            it->a->flags &= ~1;
            it->b->flags |= 1;
        }
        func_02048108(data_02139fa4, 0x2b, 0, 6, 0, 0);
        return;
    }
    if (*(s32 *) (a + 0xc0) == -1) {
        return;
    }
    h = data_02127b30[7].h;
    w = data_02127b30[7].w;
    y = data_02127b30[7].y;
    x = data_02127b30[7].x;
    if (px >= x && px < x + w && py >= y && py < y + h) {
        hit = 1;
    } else {
        hit = 0;
    }
    if (hit == 0) {
        return;
    }
    func_020d59bc(0x159);
    (*(Obj **) (a + 0x98))->flags &= ~1;
    (*(Obj **) (a + 0x9c))->flags |= 1;
    if (*(s32 *) (a + 0xc0) < 6) {
        a[0xbc]                         = 0;
        a[0xcc]                         = 0;
        *(u8 **) (data_02139fa4 + 0x28) = a != 0 ? a + 0x24 : a;
        func_0205871c(data_02139fa4, 0x97b, 0x97a, 3, 1, 1);
    } else {
        *(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x428) = 5;
    }
}
